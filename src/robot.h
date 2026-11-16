#pragma once
#include "types.h"

namespace rescue {
struct Robot {
    int id = 0;
    int locationIndex = NO_INDEX; // Last reached vertex; not a raw input ID.
    Capability capability = Capability::General;
    RobotState state = RobotState::Available;
    double maxBattery = 0;
    double battery = 0;
    int requestIndex = NO_INDEX;
    int currentRoadIndex = NO_INDEX;
    int destinationIndex = NO_INDEX;
    double edgeCostRemaining = 0;
    // TODO: add an owned route and online-resumption state once policies are agreed.
};
bool canServe(Capability capability, Category category);
} // namespace rescue
