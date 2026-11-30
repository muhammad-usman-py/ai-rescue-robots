#include "dispatcher.h"
#include <stdexcept>

void Dispatcher::installRoute(Robot& r,const Environment& e,int target,const RouteMap& map) // robot , environment , target location , route map 
{
    // Install a route for the robot
    r.routeLength=Pathfinder().reconstruct(e,map,r.locationIndex,target,r.route); //Stores number of roads to the route (Creates a pathfinder object and reconstructs the route(environment , route map , robot current location , taret location , route array)
    if(r.routeLength<0) // if number of roads is less than 0 (meaning no route was found)
      throw std::logic_error("Attempted to install unreachable route");
    r.routePosition=0;  // Reset the route position to the beginning
    r.routeRevision=e.revision;  // if there are any revisions in the environment, update the robot's route revision too.
    r.targetIndex=target; // robot's target location is set to the specified target index
}
void Dispatcher::assign(Scenario& s,PendingQueue (&queues)[5],int tick,const RouteMap& chargers,EventLogger& log)
{
    bool pending=false; // initially no pending requests

    for(int i=0;i<5;++i)
     {
        if(queues[i].front()!=nullptr)  // if queue is not empty, meaning there are pending requests
          pending=true;
    }
    if(!pending) // No requests to assign, so return early
     return;
    Array<RouteMap> paths(s.robots.size()); // Create an array of RouteMap objects, one for each robot (storing eachs robot's shortest path to all locations)
    for(int i=0;i<s.robots.size();++i) 
    {
        if(s.robots[i].state==ROBOT_AVAILABLE) // if the robot is available, calculate its shortest paths to all locations in the environment
          {
            Pathfinder().shortestPaths(s.environment,s.robots[i].locationIndex,paths[i]);
          }
    }
    for(int urgency=4;urgency>=0;--urgency) 
    {
        const PendingNode* node=queues[urgency].front(); // Get the head of highest urgency queue
        while(node) // Traverse until the end of the queue
        {
            int qi=node->requestIndex; // get the request index (stored in requests array)
            node=node->next; 
            RescueRequest& q=s.requests[qi]; // Get the actual request object
            int best=NO_INDEX, candidates=0;
            double bestCost=INF;
            for(int i=0;i<s.robots.size();++i) // Traverse through all robots
            {
                Robot& r=s.robots[i];
                if(r.state!=ROBOT_AVAILABLE || !canServe(r.capability,q.category)) // if robot is not available or cannot serve the request based on capability and category, skip to next robot
                  continue;

                // Calculate the cost of sending this robot to the request location
                double cost=paths[i].distance[q.locationIndex]; // shortest distane of robot to target location
                double reserve=chargers.distance[q.locationIndex]; // shortest distance between charger and target location
                if(cost>=INF || reserve>=INF) // if location is unreachable or charger is unreachable, skip to next robot
                  continue;
                  // needed = battery needed to reach + needed to work
                double needed=(cost+reserve)*s.parameters.batteryPerCostUnit+q.workStepsRemaining*s.parameters.batteryPerWorkStep;
                if(needed>r.battery+EPS) 
                  continue;
                ++candidates;
                // Determine which robot is best candidate (incase of tie choose smaller id robot)
                if(best==NO_INDEX || cost<bestCost || (cost==bestCost && r.id<s.robots[best].id)) 
                {
                    best=i; 
                    bestCost=cost;
                }
            }
            // If no robot qualifies
            if(best==NO_INDEX) 
            {
                log.record(tick,"WAIT_REQUEST",-1,q.id,s.environment.locations[q.locationIndex].id,-1,"PENDING","PENDING",0,-1,"no idle capable reachable energy-feasible robot");
                continue;
            }
            // Assign the best robot to the request
            Robot& r=s.robots[best];
            installRoute(r,s.environment,q.locationIndex,paths[best]);
            if(!queues[urgency].remove(qi)) 
              throw std::logic_error("Pending queue lost request");

            q.assignedRobotIndex=best; 
            q.state=REQUEST_ASSIGNED; 
            ++q.assignmentCount;
            r.requestIndex=qi; 
            r.state=ROBOT_TRAVELLING;
            if(candidates>1) 
            { 
                ++q.conflictCount;
                log.record(tick,"CONFLICT",r.id,q.id,-1,-1,"","",candidates,r.battery,"minimum cost then robot ID");
            }
            log.record(tick,"ASSIGN",r.id,q.id,s.environment.locations[q.locationIndex].id,-1,"PENDING","ASSIGNED",bestCost,r.battery,"urgency then FIFO; action starts next tick");
            log.record(tick,"ROBOT_STATE",r.id,q.id,s.environment.locations[r.locationIndex].id,-1,"AVAILABLE","TRAVELLING",0,r.battery,"assigned");
        }
    }
}
