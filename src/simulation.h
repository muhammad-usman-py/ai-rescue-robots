#pragma once
#include "scenario.h"
#include "pending_queue.h"
#include "dispatcher.h"
#include "event_logger.h"
#include <iosfwd>
namespace rescue {
class Simulation {
    Scenario& scenario_;
    int tick_=0, arrivalCursor_=0, eventCursor_=0, chargerRevision_=-1;
    PendingQueue pending_[5];
    Dispatcher dispatcher_;
    EventLogger logger_;
    RouteMap chargers_;
    void changeState(int ri,RobotState state,const char* reason);
    void release(int ri,const char* reason);
    void applyEvent(const Event& event);
    void advance(int ri);
    void move(int ri);
    void arrive(int ri);
    bool prepareTaskRoute(int ri);
    void sendToCharger(int ri);
    void consume(Robot& robot,double energy);
public:
    explicit Simulation(Scenario& scenario):scenario_(scenario) {}
    void openLog(const char* path);
    bool step();
    void run();
    int ticks() const { return tick_; }
    bool finished() const { return tick_>=scenario_.parameters.maxSteps; }
    void printState(std::ostream& out) const;
    void checkInvariants() const;
    void flush() { logger_.flush(); }
};
}
