#pragma once
#include "types.h"
#include "array.h"
namespace rescue {
struct Robot {
    int id=0, locationIndex=NO_INDEX;
    Capability capability=Capability::General;
    RobotState state=RobotState::Available;
    double maxBattery=0, battery=0;
    int requestIndex=NO_INDEX, currentRoadIndex=NO_INDEX, edgeDestination=NO_INDEX;
    double edgeCostRemaining=0;
    long long edgeTicksRemaining=0;
    Array<int> route; // Connection indexes, owned by this robot.
    int routeLength=0, routePosition=0, routeRevision=-1, targetIndex=NO_INDEX;
    int onlineTicks=0, travelTicks=0, workTicks=0, chargingTicks=0;
    double movementCost=0, batteryConsumed=0, energyRecharged=0;
};
bool canServe(Capability capability, Category category);
}
