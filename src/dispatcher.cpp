#include "dispatcher.h"
#include <stdexcept>

void Dispatcher::installRoute(Robot& r,const Environment& e,int target,const RouteMap& map)
{
    r.routeLength=Pathfinder().reconstruct(e,map,r.locationIndex,target,r.route);
    if(r.routeLength<0) 
      throw std::logic_error("Attempted to install unreachable route");
    r.routePosition=0; 
    r.routeRevision=e.revision; 
    r.targetIndex=target;
}
void Dispatcher::assign(Scenario& s,PendingQueue (&queues)[5],int tick,const RouteMap& chargers,EventLogger& log)
{
    bool pending=false;

    for(int i=0;i<5;++i)
     {
        if(queues[i].front()!=nullptr) 
          pending=true;
    }
    if(!pending) 
     return;
    Array<RouteMap> paths(s.robots.size());
    for(int i=0;i<s.robots.size();++i) 
    {
        if(s.robots[i].state==ROBOT_AVAILABLE)
          {
            Pathfinder().shortestPaths(s.environment,s.robots[i].locationIndex,paths[i]);
          }
    }
    for(int urgency=4;urgency>=0;--urgency) 
    {
        const PendingNode* node=queues[urgency].front();
        while(node) 
        {
            int qi=node->requestIndex;
            node=node->next; 
            RescueRequest& q=s.requests[qi];
            int best=NO_INDEX, candidates=0;
            double bestCost=INF;
            for(int i=0;i<s.robots.size();++i) 
            {
                Robot& r=s.robots[i];
                if(r.state!=ROBOT_AVAILABLE || !canServe(r.capability,q.category)) 
                  continue;

                double cost=paths[i].distance[q.locationIndex];
                double reserve=chargers.distance[q.locationIndex];
                if(cost>=INF || reserve>=INF) 
                  continue;
                double needed=(cost+reserve)*s.parameters.batteryPerCostUnit+q.workStepsRemaining*s.parameters.batteryPerWorkStep;
                if(needed>r.battery+EPS) 
                  continue;
                ++candidates;
                if(best==NO_INDEX || cost<bestCost || (cost==bestCost && r.id<s.robots[best].id)) 
                {
                    best=i; 
                    bestCost=cost;
                }
            }
            if(best==NO_INDEX) 
            {
                log.record(tick,"WAIT_REQUEST",-1,q.id,s.environment.locations[q.locationIndex].id,-1,"PENDING","PENDING",0,-1,"no idle capable reachable energy-feasible robot");
                continue;
            }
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
