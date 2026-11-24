#pragma once
#include "types.h"
#include "array.h"

struct Robot {
    int id=0, locationIndex=NO_INDEX;
    int capability=CAPABILITY_GENERAL;
    int state=ROBOT_AVAILABLE;
    double maxBattery=0, battery=0;
    int requestIndex=NO_INDEX, currentRoadIndex=NO_INDEX, edgeDestination=NO_INDEX;
    double edgeCostRemaining=0; // Remaining cost to traverse the current edge.
    long long edgeTicksRemaining=0; // Remaining ticks to traverse the current edge.
    Array<int> route; //Custom array imported from array.h It Stores the route of the robot as an array of integers, where each integer represents a location index in the route.
    int routeLength=0, routePosition=0, routeRevision=-1, targetIndex=NO_INDEX;
    int onlineTicks=0, travelTicks=0, workTicks=0, chargingTicks=0; // Counters for various activities of the robot, such as online time, travel time, work time, and charging time.
    double movementCost=0, batteryConsumed=0, energyRecharged=0; // Counters for energy-related metrics, including movement cost, battery consumed, and energy recharged.
};
bool canServe(int capability, int category);
