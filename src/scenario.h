#pragma once
#include "environment.h"
#include "robot.h"
#include "rescue_request.h"
#include "event.h"

namespace rescue {
// Sole owner of loaded records; helpers borrow references, never delete them.
class Scenario {
public:
    Scenario() = default;
    ~Scenario();
    Scenario(const Scenario&) = delete;
    Scenario& operator=(const Scenario&) = delete;
    char name[TEXT_CAPACITY] = {};
    Parameters parameters;
    Environment environment;
    Robot* robots = nullptr;
    RescueRequest* requests = nullptr;
    Event* events = nullptr;
    int robotCount = 0;
    int requestCount = 0;
    int eventCount = 0;
};
} // namespace rescue
