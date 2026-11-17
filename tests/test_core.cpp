#include "scenario_loader.h"
#include "simulation.h"
#include "pathfinder.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cstring>
#include <cstdio>
using namespace rescue;
namespace {
int checks=0;
void check(bool value,const char* reason) { ++checks; if(!value) throw std::runtime_error(reason); }
void near(double a,double b,const char* reason) { check(std::fabs(a-b)<1e-7,reason); }
void queueTests() {
    PendingQueue q;
    check(q.front()==nullptr,"empty queue"); check(!q.remove(4),"remove absent");
    q.enqueue(3); q.enqueue(5); q.enqueue(7);
    check(q.front()->requestIndex==3,"FIFO head"); check(q.remove(5),"remove middle");
    check(q.front()->next->requestIndex==7,"middle links"); check(q.remove(7),"remove tail");
    q.enqueue(9); check(q.front()->next->requestIndex==9,"tail repair");
    check(q.remove(3),"remove head"); check(q.remove(9),"remove last");
    q.enqueue(11); check(q.contains(11),"reuse empty queue");
}
void routeTests() {
    // Independent Floyd-Warshall oracle on deterministic generated small graphs.
    unsigned seed=7;
    for(int trial=0;trial<30;++trial) {
        Environment e; const int n=8; e.locations.reset(n); e.connections.reset(20);
        for(int i=0;i<n;++i) { e.locations[i].id=100-3*i; e.locations[i].type=LocationType::Building; }
        e.locations[1].type=LocationType::Charging; e.locations[6].type=LocationType::Charging;
        double expected[n][n];
        for(int i=0;i<n;++i) for(int j=0;j<n;++j) expected[i][j]=i==j?0:INF;
        for(int i=0;i<20;++i) {
            auto next=[&seed]() { seed=1664525u*seed+1013904223u; return seed; };
            Connection& c=e.connections[i]; c.id=i+1;
            c.fromIndex=static_cast<int>((next()>>8)%n); c.toIndex=static_cast<int>((next()>>8)%n);
            c.cost=1+(next()>>8)%9; c.open=(next()>>8)%4!=0;
            if(c.open && c.cost<expected[c.fromIndex][c.toIndex])
                expected[c.fromIndex][c.toIndex]=expected[c.toIndex][c.fromIndex]=c.cost;
        }
        e.buildAdjacency();
        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            if(expected[i][k]+expected[k][j]<expected[i][j]) expected[i][j]=expected[i][k]+expected[k][j];
        for(int source=0;source<n;++source) {
            RouteMap paths; Pathfinder().shortestPaths(e,source,paths);
            for(int target=0;target<n;++target) {
                check(paths.distance[target]==expected[source][target],"Dijkstra differs from Floyd-Warshall");
                Array<int> roads; int len=Pathfinder().reconstruct(e,paths,source,target,roads);
                if(expected[source][target]>=INF) check(len==-1,"unreachable reconstruction");
                else {
                    double cost=0; int vertex=source;
                    for(int j=0;j<len;++j) {
                        const Connection& c=e.connections[roads[j]];
                        check(c.open && (c.fromIndex==vertex || c.toIndex==vertex),"reconstructed edge invalid");
                        vertex=c.fromIndex==vertex?c.toIndex:c.fromIndex; cost+=c.cost;
                    }
                    check(vertex==target,"wrong route endpoint"); near(cost,expected[source][target],"wrong route cost");
                }
            }
        }
        RouteMap chargers; Pathfinder().chargerPaths(e,chargers);
        for(int i=0;i<n;++i) {
            double best=expected[i][1]<expected[i][6]?expected[i][1]:expected[i][6];
            check(chargers.distance[i]==best,"multi-source charger distance");
            if(best<INF) {
                int owner=expected[i][1]<expected[i][6]?1:6; // ID at 6 is smaller on a tie.
                check(chargers.charger[i]==owner,"charger ID tie");
            }
        }
    }
}
void simulationTests() {
    Scenario transaction;
    ScenarioLoader().load("data/scenario_provided.txt",transaction);
    bool rejected=false;
    try { ScenarioLoader().load("tests/invalid/duplicate_location.txt",transaction); }
    catch(const std::runtime_error&) { rejected=true; }
    check(rejected && transaction.requests.size()==60 && transaction.environment.locations.size()==56,
          "failed load must preserve original scenario");
    for(int i=0;i<25;++i) ScenarioLoader().load("tests/fixtures/offline_work.txt",transaction);
    check(transaction.requests.size()==1,"safe repeated scenario replacement");
    const char* files[]={"offline_work","offline_edge","fractional_crossing","blocked_crossing",
        "same_location","unreachable_head","station_during_work","unsorted_records","zero_requests",
        "no_charger","horizon_pending","equal_robot_ids","decimal_ticks","tiny_edge"};
    for(const char* file:files) {
        char path[256]; std::snprintf(path,sizeof(path),"tests/fixtures/%s.txt",file);
        Scenario s; ScenarioLoader().load(path,s); Simulation sim(s); sim.run(); sim.checkInvariants();
        check(sim.ticks()==s.parameters.maxSteps,"full horizon"); check(!sim.step(),"no step beyond horizon");
        if(std::strcmp(file,"no_charger")==0) check(s.requests[0].state==RequestState::Pending,"no charger must wait");
        else if(std::strcmp(file,"horizon_pending")==0) {
            check(s.requests[0].state==RequestState::Assigned,"unfinished assignment preserved");
            near(s.robots[0].movementCost,2,"partial edge accounting at horizon");
        } else for(int i=0;i<s.requests.size();++i) check(s.requests[i].state==RequestState::Completed,"fixture completion");
        if(std::strcmp(file,"offline_work")==0) {
            check(s.requests[0].completionTime==9,"offline work timing");
            check(s.requests[0].firstArrivalTime==1,"response time retained");
            check(s.requests[0].releaseCount==1 && s.requests[0].assignmentCount==2,"offline reassignment");
            check(s.robots[0].workTicks==4,"work progress retained");
        }
        if(std::strcmp(file,"offline_edge")==0) {
            check(s.requests[0].completionTime==9,"offline edge timing");
            near(s.robots[0].movementCost,10,"paused crossing cost");
            check(s.robots[0].onlineTicks==18,"offline denominator");
        }
        if(std::strcmp(file,"fractional_crossing")==0) {
            check(s.requests[0].firstArrivalTime==2 && s.requests[0].completionTime==3,"ceil edge ticks");
            near(s.robots[0].movementCost,5,"fractional energy cost");
        }
        if(std::strcmp(file,"same_location")==0) check(s.requests[0].completionTime==2,"same-location next-tick start");
        if(std::strcmp(file,"decimal_ticks")==0) check(s.requests[0].firstArrivalTime==10,"decimal speed tick count");
        if(std::strcmp(file,"tiny_edge")==0) check(s.requests[0].firstArrivalTime==2,"small remainder must take second tick");
        if(std::strcmp(file,"unreachable_head")==0) check(s.requests[1].completionTime<s.requests[0].completionTime,"unreachable head starvation");
        if(std::strcmp(file,"station_during_work")==0) check(s.robots[0].workTicks==4 && s.requests[0].releaseCount==1,"station interruption");
        if(std::strcmp(file,"equal_robot_ids")==0) check(s.robots[1].workTicks==1 && s.robots[0].workTicks==0,"lowest external robot ID");
    }
}
}
int main() {
    try {
        queueTests(); routeTests(); simulationTests();
        check(canServe(Capability::General,Category::Fire),"GENERAL capability");
        check(!canServe(Capability::Medical,Category::Fire),"specialist mismatch");
        std::cout << "PASS " << checks << " C++ assertions\n";
    } catch(const std::exception& e) { std::cerr << "FAIL: " << e.what() << '\n'; return 1; }
}
