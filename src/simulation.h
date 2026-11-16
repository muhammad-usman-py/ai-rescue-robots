#pragma once
#include "scenario.h"
#include "pending_queue.h"
#include "dispatcher.h"
#include "event_logger.h"
#include "statistics.h"
namespace rescue {
class Simulation {
public:
    explicit Simulation(Scenario& scenario) : scenario_(scenario) {}
    void step();
    void run();
    void printState() const;
private:
    Scenario& scenario_;
    int tick_ = 0;
    PendingQueue pending_[5];
    Dispatcher dispatcher_;
    EventLogger logger_;
    Statistics statistics_;
    // TODO: stable due-record index arrays/cursors, event application, movement,
    // work, recharging, rerouting, offline recovery, and termination.
};
} // namespace rescue
