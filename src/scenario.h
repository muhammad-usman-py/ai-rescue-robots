#pragma once
#include "environment.h"
#include "robot.h"
#include "rescue_request.h"
#include "event.h"
namespace rescue {
class Scenario {
public:
    char name[TEXT_CAPACITY]={};
    Parameters parameters;
    Environment environment;
    Array<Robot> robots;
    Array<RescueRequest> requests;
    Array<Event> events;
    Array<int> arrivalOrder, eventOrder;
    Scenario()=default;
    Scenario(const Scenario&)=delete;
    Scenario& operator=(const Scenario&)=delete;
    void swap(Scenario& other) noexcept;
    int findRobotIndex(int id) const;
    int findRequestIndex(int id) const;
    void sortDueRecords();
};
}
