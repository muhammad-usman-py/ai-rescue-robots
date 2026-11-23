#pragma once
#include "types.h"
#include "array.h"

struct Robot {
    int id=0, locationIndex=NO_INDEX;
    int capability=CAPABILITY_GENERAL;
    int state=ROBOT_AVAILABLE;
    double maxBattery=0, battery=0;
    int requestIndex=NO_INDEX, currentRoadIndex=NO_INDEX, edgeDestination=NO_INDEX;
    double edgeCostRemaining=0;
    long long edgeTicksRemaining=0;
    Array<int> route; 
    int routeLength=0, routePosition=0, routeRevision=-1, targetIndex=NO_INDEX;
    int onlineTicks=0, travelTicks=0, workTicks=0, chargingTicks=0;
    double movementCost=0, batteryConsumed=0, energyRecharged=0;
};
bool canServe(int capability, int category);
