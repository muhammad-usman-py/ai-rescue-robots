#pragma once
#include "scenario.h"
#include "pending_queue.h"
namespace rescue {
class EventLogger;
class Dispatcher {
public:
    // queues[0] is urgency 1; queues[4] is urgency 5.
    // TODO: scan all pending work, choose feasible robot by cost then ID.
    void assign(Scenario& scenario, PendingQueue (&queues)[5],
                int tick, EventLogger& logger);
};
} // namespace rescue
