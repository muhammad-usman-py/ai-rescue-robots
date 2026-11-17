#include "scenario_loader.h"
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cctype>
#include <cstdio>
#include <stdexcept>
namespace rescue {
namespace {
class Reader {
    std::ifstream input_;
    char line_[4096] = {};
public:
    char* token[10] = {};
    int lineNumber=0, count=0;
    explicit Reader(const char* path):input_(path) {
        if(!input_) throw std::runtime_error("Cannot open scenario file");
    }
    [[noreturn]] void fail(const char* reason) const {
        char message[512];
        std::snprintf(message,sizeof(message),"Input line %d: %s",lineNumber,reason);
        throw std::runtime_error(message);
    }
    bool next() {
        while(true) {
            if(!input_.getline(line_,sizeof(line_))) {
                if(input_.eof() && input_.gcount()==0) return false;
                fail("line too long or input read failed");
            }
            ++lineNumber;
            char* p=line_;
            while(*p && std::isspace(static_cast<unsigned char>(*p))) ++p;
            if(!*p || *p=='#') continue;
            count=0;
            while(*p) {
                if(count==10) fail("too many fields");
                token[count++]=p;
                while(*p && !std::isspace(static_cast<unsigned char>(*p))) ++p;
                if(*p) *p++='\0';
                while(*p && std::isspace(static_cast<unsigned char>(*p))) ++p;
            }
            return true;
        }
    }
    void require(int fields) {
        if(!next()) fail("unexpected end of file");
        if(count!=fields) fail("incorrect number of fields / section count mismatch");
    }
    int integer(int field,int low,int high) const {
        errno=0; char* end=nullptr;
        long value=std::strtol(token[field],&end,10);
        if(errno || end==token[field] || *end || value<low || value>high) fail("integer out of range or malformed");
        return static_cast<int>(value);
    }
    double number(int field,double low,double high) const {
        errno=0; char* end=nullptr;
        double value=std::strtod(token[field],&end);
        if(errno || end==token[field] || *end || !std::isfinite(value) || value<low || value>high)
            fail("numeric value out of range or malformed");
        return value;
    }
    int section(const char* expected,int low,int high) {
        require(2);
        if(std::strcmp(token[0],expected)!=0) fail("missing, duplicate, or out-of-order section");
        return integer(1,low,high);
    }
    void text(int field,char* target) const {
        if(std::strlen(token[field])>=TEXT_CAPACITY) fail("name exceeds 127 bytes");
        std::strcpy(target,token[field]);
    }
    template<class T> T enumeration(int field,int choices) const {
        for(int i=0;i<choices;++i) if(std::strcmp(token[field],name(static_cast<T>(i)))==0) return static_cast<T>(i);
        fail("unknown type, capability, category, or event");
    }
};
int location(Reader& rd,const Environment& e,int rawId) {
    int index=e.findLocationIndex(rawId);
    if(index==NO_INDEX) rd.fail("reference to unknown location ID");
    return index;
}
}
void ScenarioLoader::load(const char* path,Scenario& target) const {
    Reader rd(path);
    Scenario s; // Commit to target only after every check and allocation succeeds.
    rd.require(2);
    if(std::strcmp(rd.token[0],"SCENARIO")!=0) rd.fail("expected SCENARIO name");
    rd.text(1,s.name);
    bool seen[5]={};
    const char* keys[]={"max_steps","speed","battery_per_cost_unit","battery_per_work_step","recharge_per_step"};
    for(int i=0;i<5;++i) {
        rd.require(3);
        if(std::strcmp(rd.token[0],"PARAM")!=0) rd.fail("expected five PARAM records");
        int key=NO_INDEX;
        for(int j=0;j<5;++j) if(std::strcmp(rd.token[1],keys[j])==0) key=j;
        if(key==NO_INDEX || seen[key]) rd.fail("unknown or duplicate parameter");
        seen[key]=true;
        if(key==0) s.parameters.maxSteps=rd.integer(2,1,1000000);
        else {
            double v=rd.number(2,1e-6,1e6);
            if(key==1) s.parameters.speed=v;
            if(key==2) s.parameters.batteryPerCostUnit=v;
            if(key==3) s.parameters.batteryPerWorkStep=v;
            if(key==4) s.parameters.rechargePerStep=v;
        }
    }
    Environment& e=s.environment;
    e.locations.reset(rd.section("LOCATIONS",1,2000));
    for(int i=0;i<e.locations.size();++i) {
        rd.require(3);
        int id=rd.integer(0,1,INT_MAX);
        if(e.findLocationIndex(id)!=NO_INDEX) rd.fail("duplicate location ID");
        e.locations[i].id=id; rd.text(1,e.locations[i].name);
        e.locations[i].type=rd.enumeration<LocationType>(2,6);
    }
    e.connections.reset(rd.section("CONNECTIONS",0,20000));
    for(int i=0;i<e.connections.size();++i) {
        rd.require(5); Connection& c=e.connections[i];
        int id=rd.integer(0,1,INT_MAX);
        if(e.findConnectionIndex(id)!=NO_INDEX) rd.fail("duplicate connection ID");
        c.id=id;
        c.fromIndex=location(rd,e,rd.integer(1,1,INT_MAX));
        c.toIndex=location(rd,e,rd.integer(2,1,INT_MAX));
        c.cost=rd.number(3,1e-6,1e6);
        if(std::strcmp(rd.token[4],"OPEN")==0) c.open=true;
        else if(std::strcmp(rd.token[4],"BLOCKED")==0) c.open=false;
        else rd.fail("connection status must be OPEN or BLOCKED");
    }
    s.robots.reset(rd.section("ROBOTS",1,200));
    for(int i=0;i<s.robots.size();++i) {
        rd.require(5); Robot& robot=s.robots[i];
        int id=rd.integer(0,1,INT_MAX);
        if(s.findRobotIndex(id)!=NO_INDEX) rd.fail("duplicate robot ID");
        robot.id=id; robot.locationIndex=location(rd,e,rd.integer(1,1,INT_MAX));
        robot.capability=rd.enumeration<Capability>(2,5);
        robot.maxBattery=rd.number(3,1e-6,1e9);
        robot.battery=rd.number(4,0,robot.maxBattery);
    }
    s.requests.reset(rd.section("REQUESTS",0,20000));
    for(int i=0;i<s.requests.size();++i) {
        rd.require(6); RescueRequest& q=s.requests[i];
        int id=rd.integer(0,1,INT_MAX);
        if(s.findRequestIndex(id)!=NO_INDEX) rd.fail("duplicate request ID");
        q.id=id; q.reportTime=rd.integer(1,0,s.parameters.maxSteps-1);
        q.locationIndex=location(rd,e,rd.integer(2,1,INT_MAX));
        q.category=rd.enumeration<Category>(3,4); q.urgency=rd.integer(4,1,5);
        q.durationSteps=rd.integer(5,1,1000000); q.workStepsRemaining=q.durationSteps; q.fileOrder=i;
    }
    s.events.reset(rd.section("EVENTS",0,20000));
    for(int i=0;i<s.events.size();++i) {
        if(!rd.next()) rd.fail("missing event record");
        if(rd.count!=3 && rd.count!=4) rd.fail("wrong event field count");
        Event& ev=s.events[i]; ev.fileOrder=i;
        ev.time=rd.integer(0,0,s.parameters.maxSteps-1); ev.type=rd.enumeration<EventType>(1,7);
        if(rd.count!=(ev.type==EventType::SetUrgency?4:3)) rd.fail("wrong event field count");
        int raw=rd.integer(2,1,INT_MAX);
        switch(ev.type) {
        case EventType::Block: case EventType::Unblock: ev.targetIndex=e.findConnectionIndex(raw); break;
        case EventType::StationDown: case EventType::StationUp:
            ev.targetIndex=location(rd,e,raw);
            if(e.locations[ev.targetIndex].type!=LocationType::Charging) rd.fail("station event must target CHARGING location");
            break;
        case EventType::RobotOffline: case EventType::RobotOnline: ev.targetIndex=s.findRobotIndex(raw); break;
        case EventType::SetUrgency:
            ev.targetIndex=s.findRequestIndex(raw); ev.value=rd.integer(3,1,5); break;
        }
        if(ev.targetIndex==NO_INDEX) rd.fail("event references unknown ID");
    }
    rd.require(1);
    if(std::strcmp(rd.token[0],"END")!=0) rd.fail("expected END / section count mismatch");
    if(rd.next()) rd.fail("unexpected content after END");
    e.buildAdjacency(); s.sortDueRecords(); target.swap(s);
}
}
