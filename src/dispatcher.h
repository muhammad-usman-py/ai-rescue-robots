#pragma once
#include "scenario.h"
#include "pending_queue.h"
#include "pathfinder.h"
#include "event_logger.h"
namespace rescue {
class Dispatcher {
public:
    void assign(Scenario& scenario,PendingQueue (&queues)[5],int tick,
                const RouteMap& chargers,EventLogger& logger) const;
    static void installRoute(Robot& robot,const Environment& env,int target,const RouteMap& map);
};
}
