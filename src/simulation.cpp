#include "simulation.h"
#include <ostream>
#include <stdexcept>
#include <cmath>

using namespace std;

void Simulation::openLog(const char* path) {
    if(tick_!=0)
        throw logic_error("Open log before simulation starts");
    logger_.open(path);
    for(int i=0;i<scenario_.robots.size();++i) {
        const Robot& r=scenario_.robots[i];
        logger_.record(-1,"INITIAL_ROBOT",r.id,-1,scenario_.environment.locations[r.locationIndex].id,
            -1,"",robotStateName(r.state),r.maxBattery,r.battery,capabilityName(r.capability));
    }
}

void Simulation::changeState(int ri,int next,const char* reason) {
    Robot& r=scenario_.robots[ri];
    if(r.state==next)
        return;
    logger_.record(tick_,"ROBOT_STATE",r.id,r.requestIndex<0?-1:scenario_.requests[r.requestIndex].id,
        scenario_.environment.locations[r.locationIndex].id,-1,robotStateName(r.state),robotStateName(next),0,r.battery,reason);
    r.state=next;
}

// Hammad's Function (Release a robot from its assigned request and return it to the pending queue)
void Simulation::release(int ri,const char* reason) {
    Robot& r=scenario_.robots[ri]; // get the robot(whose request is to be released) from the scenario
    if(r.requestIndex==NO_INDEX) // if the robot has no request then no need to release
        return;
    int qi=r.requestIndex; // get the request index
    RescueRequest& q=scenario_.requests[qi]; // get the actual request
    // Log the release
    logger_.record(tick_,"RELEASE",r.id,q.id,scenario_.environment.locations[q.locationIndex].id,-1,
        requestStateName(q.state),"PENDING",q.workStepsRemaining,r.battery,reason);
    // Change the robots and request parameters
    q.state=REQUEST_PENDING;
    q.assignedRobotIndex=NO_INDEX;
    ++q.releaseCount;
    pending_[q.urgency-1].enqueue(qi);
    r.requestIndex=NO_INDEX;
    r.routeLength=r.routePosition=0;
    r.targetIndex=NO_INDEX;
}

// Hammad's Function (Apply events)
void Simulation::applyEvent(const Event& ev) {
    Scenario& s=scenario_;
    Environment& e=s.environment;
    int robot=-1,request=-1,location=-1,road=-1;
    switch(ev.type) {
        // If event is block or unblock:
        case EVENT_BLOCK:
        case EVENT_UNBLOCK: {
            Connection& c=e.connections[ev.targetIndex]; // get the road where the event is applied
            road=c.id; // get the road id
            bool open=ev.type==EVENT_UNBLOCK; // determine if the road is being opened or closed
            if(c.open!=open) { // Incase of any revisions (current road state differes from the event state)
                c.open=open; // Change the road state to the event state
                ++e.revision;
            }
            break;
        }
        // If event is station down or station up:
        case EVENT_STATION_DOWN:
        case EVENT_STATION_UP: {
            Location& l=e.locations[ev.targetIndex]; // get the station where the event is applied
            location=l.id; // get the station id
            bool online=ev.type==EVENT_STATION_UP; // determine if the station is being opened or closed
            if(l.stationOnline!=online) { // Incase of revisions update the new state
                l.stationOnline=online;
                ++e.revision;
            }
            break;
        }
        // If we have to change the urgency of a request:
        case EVENT_SET_URGENCY: {
            RescueRequest& q=s.requests[ev.targetIndex]; // get the request where the event is applied
            request=q.id; // get the request id
            if(!isTerminal(q.state) && q.urgency!=ev.value) { // If the request is completed or failed or if the new urgency is same then skip
                // If the request is pending, we need to remove it from the old urgency queue and add it to the new urgency queue
                if(q.state==REQUEST_PENDING) { 
                    if(!pending_[q.urgency-1].remove(ev.targetIndex)) { // remove it from old queue
                        throw logic_error("Missing pending urgency entry");
                    }
                    pending_[ev.value-1].enqueue(ev.targetIndex); // add it to the new queue
                }
                q.urgency=ev.value; // update the urgency of the request
            }
            break;
        }
        // If we have to change the state of a robot to offline:
        case EVENT_ROBOT_OFFLINE: {
            Robot& r=s.robots[ev.targetIndex]; // get the robot where the event is applied
            robot=r.id; // get the robot id
            if(r.state!=ROBOT_OFFLINE) { // if robot is not already offline
                release(ev.targetIndex,"robot offline; completed work retained"); // release the work it was assigned
                r.routeLength=r.routePosition=0; // reset the robot route
                r.targetIndex=NO_INDEX; // reset robot target
                changeState(ev.targetIndex,ROBOT_OFFLINE,"scheduled offline event"); // change state from online to offline
            }
            break;
        }
        // If we have to change the state of a robot to online:
        case EVENT_ROBOT_ONLINE: {
            Robot& r=s.robots[ev.targetIndex]; // get the robot where the event is applied
            robot=r.id; // get the robot id
            if(r.state==ROBOT_OFFLINE) // if robot is not already online simply change the state
                changeState(ev.targetIndex,r.currentRoadIndex==NO_INDEX?ROBOT_AVAILABLE:ROBOT_RETURNING,
                    "online; finish retained crossing without old assignment");
            break;
        }
    }
    // Log the final state of the event applied
    logger_.record(tick_,eventTypeName(ev.type),robot,request,location,road,"","",ev.value,-1,
        "scheduled event applied in file order");
}

void Simulation::consume(Robot& r,double energy) {
    if(!isfinite(energy) || energy<0 || energy>r.battery+EPS)
        throw logic_error("Battery constraint violated");

    if(energy>r.battery)
        energy=r.battery;
    r.battery-=energy;
    r.batteryConsumed+=energy;
}

bool Simulation::prepareTaskRoute(int ri) {
    Scenario& s=scenario_;
    Robot& r=s.robots[ri];
    RescueRequest& q=s.requests[r.requestIndex];
    Environment& e=s.environment;
    if(r.routeRevision!=e.revision) {
        RouteMap map;
        Pathfinder().shortestPaths(e,r.locationIndex,map);
        if(map.distance[q.locationIndex]>=INF) {
            release(ri,"no route after environment change");
            changeState(ri,ROBOT_AVAILABLE,"route unavailable");
            return false;
        }
        Dispatcher::installRoute(r,e,q.locationIndex,map);
        logger_.record(tick_,"REROUTE",r.id,q.id,e.locations[r.locationIndex].id,-1,"","",
            map.distance[q.locationIndex],r.battery,"environment revision changed");
    }
    double distance=0;
    for(int i=r.routePosition;i<r.routeLength;++i)
        distance+=e.connections[r.route[i]].cost;
    double reserve=chargers_.distance[q.locationIndex];
    double needed=(distance+reserve)*s.parameters.batteryPerCostUnit+
        q.workStepsRemaining*s.parameters.batteryPerWorkStep;
    if(reserve>=INF || needed>r.battery+EPS) {
        release(ri,"task or charger reserve no longer feasible");
        changeState(ri,ROBOT_AVAILABLE,"energy plan invalidated");
        return false;
    }
    return true;
}

void Simulation::sendToCharger(int ri) {
    Scenario& s=scenario_;
    Robot& r=s.robots[ri];
    Environment& e=s.environment;
    r.routeLength=r.routePosition=0;
    r.targetIndex=NO_INDEX;
    if(r.battery>=r.maxBattery-EPS) {
        changeState(ri,ROBOT_AVAILABLE,"battery full");
        return;
    }
    int target=chargers_.charger[r.locationIndex];
    double distance=chargers_.distance[r.locationIndex];
    if(target==NO_INDEX || distance*s.parameters.batteryPerCostUnit>r.battery+EPS) {
        changeState(ri,ROBOT_AVAILABLE,"no reachable affordable operating charger");
        logger_.record(tick_,"WAIT_CHARGER",r.id,-1,e.locations[r.locationIndex].id,-1,"","",0,r.battery,
            "wait safely; reconsider next tick");
        return;
    }
    if(target==r.locationIndex) {
        r.targetIndex=target;
        changeState(ri,ROBOT_RECHARGING,"at operating charger");
        return;
    }
    RouteMap paths;
    Pathfinder().shortestPaths(e,r.locationIndex,paths);
    Dispatcher::installRoute(r,e,target,paths);
    changeState(ri,ROBOT_RETURNING,"seek closest operating charger");
    logger_.record(tick_,"CHARGER_ROUTE",r.id,-1,e.locations[target].id,-1,"","",distance,r.battery,
        "minimum cost then station ID");
}

// Hammad's Function (Arrive at the target location and perform the necessary actions based on the robot's state and request)
void Simulation::arrive(int ri) {
    Scenario& s=scenario_; // get the scenario
    Robot& r=s.robots[ri]; // get the robot that has arrived
    Environment& e=s.environment; // get the environment
    // If the robot has an assigned request and has arrived at request location
    if(r.requestIndex!=NO_INDEX && r.locationIndex==s.requests[r.requestIndex].locationIndex) {
        RescueRequest& q=s.requests[r.requestIndex]; // Get the actual request
        if(q.firstArrivalTime==NO_INDEX) { // record first arrival time(tick)
            q.firstArrivalTime=tick_;
        }
        logger_.record(tick_,"TASK_START",r.id,q.id,e.locations[r.locationIndex].id,-1,
            requestStateName(q.state),"IN_PROGRESS",q.workStepsRemaining,r.battery,
            "work begins on following tick");
        q.state=REQUEST_IN_PROGRESS;
        changeState(ri,ROBOT_PERFORMING,"at request location");
    // If robot has no assigned request and has reached its target and the target location is charging station and the charging station is online
    } else if(r.requestIndex==NO_INDEX && r.locationIndex==r.targetIndex &&
              e.locations[r.locationIndex].type==LOCATION_CHARGING && e.locations[r.locationIndex].stationOnline) {
        changeState(ri,ROBOT_RECHARGING,"arrived at charger; recharge next tick");
    // If the robot has no assigned request and has no target
    } else if(r.requestIndex==NO_INDEX && r.targetIndex==NO_INDEX) {
        changeState(ri,ROBOT_AVAILABLE,"finished crossing after online recovery");
    }
}

void Simulation::move(int ri) {
    Scenario& s=scenario_;
    Robot& r=s.robots[ri];
    Environment& e=s.environment;
    if(r.currentRoadIndex==NO_INDEX) {
        if(r.routePosition>=r.routeLength)
            throw logic_error("Travel without a remaining route");
        int road=r.route[r.routePosition];
        const Connection& c=e.connections[road];
        if(!c.open)
            throw logic_error("Attempted entry onto a blocked road");
        if(c.fromIndex!=r.locationIndex && c.toIndex!=r.locationIndex)
            throw logic_error("Disconnected route");
        if(c.cost*s.parameters.batteryPerCostUnit>r.battery+EPS)
            throw logic_error("Cannot afford road");
        r.currentRoadIndex=road;
        r.edgeCostRemaining=c.cost;
        r.edgeTicksRemaining=static_cast<long long>(ceil(c.cost/s.parameters.speed));
        r.edgeDestination=c.fromIndex==r.locationIndex?c.toIndex:c.fromIndex;
        logger_.record(tick_,"ENTER_ROAD",r.id,r.requestIndex<0?-1:s.requests[r.requestIndex].id,
            e.locations[r.locationIndex].id,c.id,"","",c.cost,r.battery,"road open at entry");
    }
    const Connection& c=e.connections[r.currentRoadIndex];

    double progress=r.edgeTicksRemaining==1?r.edgeCostRemaining:
        (s.parameters.speed<r.edgeCostRemaining?s.parameters.speed:r.edgeCostRemaining);
    consume(r,progress*s.parameters.batteryPerCostUnit);
    r.edgeCostRemaining-=progress;
    --r.edgeTicksRemaining;
    r.movementCost+=progress;
    ++r.travelTicks;
    logger_.record(tick_,"MOVE",r.id,r.requestIndex<0?-1:s.requests[r.requestIndex].id,
        e.locations[r.locationIndex].id,c.id,"","",progress,r.battery,"one road maximum per tick");
    if(r.edgeTicksRemaining==0) {
        r.locationIndex=r.edgeDestination;
        r.currentRoadIndex=NO_INDEX;
        r.edgeDestination=NO_INDEX;
        r.edgeCostRemaining=0;
        if(r.routePosition<r.routeLength)
            ++r.routePosition;
        logger_.record(tick_,"ARRIVE_VERTEX",r.id,r.requestIndex<0?-1:s.requests[r.requestIndex].id,
            e.locations[r.locationIndex].id,c.id,"","",0,r.battery,"no work or charging in this movement tick");
        arrive(ri);
    }
}

void Simulation::advance(int ri) {
    Scenario& s=scenario_;
    Robot& r=s.robots[ri];
    Environment& e=s.environment;
    if(r.state==ROBOT_OFFLINE)
        return;
    ++r.onlineTicks;

    if(r.currentRoadIndex!=NO_INDEX) {
        move(ri);
        return;
    }
    switch(r.state) {
        case ROBOT_TRAVELLING:
            if(!prepareTaskRoute(ri))
                return;
            if(r.locationIndex==r.targetIndex)
                arrive(ri);
            else
                move(ri);
            return;

        case ROBOT_PERFORMING: {
            if(!prepareTaskRoute(ri))
                return;
            RescueRequest& q=s.requests[r.requestIndex];
            consume(r,s.parameters.batteryPerWorkStep);
            ++r.workTicks;
            --q.workStepsRemaining;
            logger_.record(tick_,"WORK",r.id,q.id,e.locations[r.locationIndex].id,-1,"","",1,r.battery,
                "one work step");
            if(q.workStepsRemaining==0) {
                q.state=REQUEST_COMPLETED;
                q.completionTime=tick_;
                q.assignedRobotIndex=NO_INDEX;
                logger_.record(tick_,"COMPLETE",r.id,q.id,e.locations[r.locationIndex].id,-1,"IN_PROGRESS",
                    "COMPLETED",0,r.battery,"completed exactly once");
                r.requestIndex=NO_INDEX;
                r.targetIndex=NO_INDEX;
                r.routeLength=r.routePosition=0;
                changeState(ri,ROBOT_AVAILABLE,"rescue completed");
            }
            return;
        }

        case ROBOT_RETURNING:
            if(r.routeRevision!=e.revision || r.targetIndex==NO_INDEX || !e.locations[r.targetIndex].stationOnline) {
                sendToCharger(ri);
                if(r.state!=ROBOT_RETURNING)
                    return;
            }
            if(r.locationIndex==r.targetIndex)
                arrive(ri);
            else
                move(ri);
            return;

        case ROBOT_RECHARGING: {
            const Location& l=e.locations[r.locationIndex];
            if(l.type!=LOCATION_CHARGING || !l.stationOnline) {
                changeState(ri,ROBOT_AVAILABLE,"charger down");
                return;
            }
            double gain=r.maxBattery-r.battery;
            if(gain>s.parameters.rechargePerStep)
                gain=s.parameters.rechargePerStep;
            if(gain>0) {
                r.battery+=gain;
                r.energyRecharged+=gain;
                ++r.chargingTicks;
                logger_.record(tick_,"RECHARGE",r.id,-1,l.id,-1,"","",gain,r.battery,"operating charger");
            }
            if(r.battery>=r.maxBattery-EPS)
                changeState(ri,ROBOT_AVAILABLE,"recharge complete");
            return;
        }

        case ROBOT_AVAILABLE:
        case ROBOT_OFFLINE:
            return;
    }
}

bool Simulation::step() {
    if(finished())
        return false;
    Scenario& s=scenario_;
    while(eventCursor_<s.eventOrder.size() && s.events[s.eventOrder[eventCursor_]].time==tick_)
        applyEvent(s.events[s.eventOrder[eventCursor_++]]);
    while(arrivalCursor_<s.arrivalOrder.size() && s.requests[s.arrivalOrder[arrivalCursor_]].reportTime==tick_) {
        int qi=s.arrivalOrder[arrivalCursor_++];
        RescueRequest& q=s.requests[qi];
        q.state=REQUEST_PENDING;
        pending_[q.urgency-1].enqueue(qi);
        logger_.record(tick_,"REQUEST_ARRIVAL",-1,q.id,s.environment.locations[q.locationIndex].id,-1,
            "FUTURE","PENDING",q.urgency,-1,categoryName(q.category));
    }
    if(chargerRevision_!=s.environment.revision) {
        Pathfinder().chargerPaths(s.environment,chargers_);
        chargerRevision_=s.environment.revision;
    }
    for(int i=0;i<s.robots.size();++i)
        advance(i);
    dispatcher_.assign(s,pending_,tick_,chargers_,logger_);
    for(int i=0;i<s.robots.size();++i)
        if(s.robots[i].state==ROBOT_AVAILABLE)
            sendToCharger(i);
    checkInvariants();
    logger_.record(tick_, "TICK_END");
    ++tick_;
    if(finished()) {
        logger_.record(tick_,"HORIZON",-1,-1,-1,-1,"","",tick_,-1,"unfinished requests remain unresolved");
        logger_.flush();
    }
    return true;
}

void Simulation::run() {
    while(step()) {
    }
}

void Simulation::printState(ostream& out) const {
    const Scenario& s=scenario_;
    out << "NEXT_TICK " << tick_ << " / " << s.parameters.maxSteps << '\n';
    s.environment.print(out);
    out << "ROBOTS " << s.robots.size() << '\n';

    for (int i = 0; i < s.robots.size(); ++i) {
        const Robot& r = s.robots[i];
        out << r.id << ' ' << robotStateName(r.state) << " location=" << s.environment.locations[r.locationIndex].id
            << " battery=" << r.battery << '/' << r.maxBattery
            << " request=" << (r.requestIndex < 0 ? -1 : s.requests[r.requestIndex].id)
            << " road=" << (r.currentRoadIndex < 0 ? -1 : s.environment.connections[r.currentRoadIndex].id)
            << " remaining_edge_cost=" << r.edgeCostRemaining << '\n';
    }

    out << "REQUESTS " << s.requests.size() << '\n';
    for (int i = 0; i < s.requests.size(); ++i) {
        const RescueRequest& q = s.requests[i];
        out << q.id << ' ' << requestStateName(q.state) << " urgency=" << q.urgency
            << " robot=" << (q.assignedRobotIndex < 0 ? -1 : s.robots[q.assignedRobotIndex].id)
            << " work_remaining=" << q.workStepsRemaining << '\n';
    }
}

void Simulation::checkInvariants() {
    const Scenario& s=scenario_;
    Array<int> membership(s.requests.size());
    for(int u=0;u<5;++u)
        for(const PendingNode* n=pending_[u].front();n;n=n->next) {
            if(n->requestIndex<0 || n->requestIndex>=s.requests.size())
                throw logic_error("Invalid queued index");
            const RescueRequest& q=s.requests[n->requestIndex];
            if(q.urgency!=u+1 || q.state!=REQUEST_PENDING || ++membership[n->requestIndex]!=1)
                throw logic_error("Invalid pending queue membership");
        }

    for(int i=0;i<s.requests.size();++i) {
        const RescueRequest& q=s.requests[i];
        if((q.state==REQUEST_PENDING)!=(membership[i]==1))
            throw logic_error("Pending request lost");
        bool owned=q.state==REQUEST_ASSIGNED || q.state==REQUEST_IN_PROGRESS;
        if(owned) {
            if(q.assignedRobotIndex<0 || q.assignedRobotIndex>=s.robots.size() ||
                s.robots[q.assignedRobotIndex].requestIndex!=i)
                throw logic_error("Broken request ownership");
        } else if(q.assignedRobotIndex!=NO_INDEX)
            throw logic_error("Unexpected request owner");
        if(q.workStepsRemaining<0 || q.workStepsRemaining>q.durationSteps ||
            (q.state==REQUEST_COMPLETED && (q.workStepsRemaining!=0 || q.completionTime<0)))
            throw logic_error("Invalid work lifecycle");
    }
    for(int i=0;i<s.robots.size();++i) {
        const Robot& r=s.robots[i];
        if(!isfinite(r.battery) || r.battery<0 || r.battery>r.maxBattery+EPS)
            throw logic_error("Invalid battery range");
        if(r.travelTicks+r.workTicks+r.chargingTicks>r.onlineTicks)
            throw logic_error("Two actions in one tick");
        if(r.requestIndex!=NO_INDEX) {
            if(r.requestIndex<0 || r.requestIndex>=s.requests.size())
                throw logic_error("Invalid robot request");
            const RescueRequest& q=s.requests[r.requestIndex];
            if(q.assignedRobotIndex!=i || !canServe(r.capability,q.category) ||
                (r.state!=ROBOT_TRAVELLING && r.state!=ROBOT_PERFORMING))
                throw logic_error("Invalid robot assignment");
            if(r.state==ROBOT_PERFORMING && (r.locationIndex!=q.locationIndex || r.currentRoadIndex!=-1))
                throw logic_error("Work away from target");
        } else if(r.state==ROBOT_TRAVELLING || r.state==ROBOT_PERFORMING)
            throw logic_error("Task state without task");
    }
}