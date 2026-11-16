#pragma once
#include "types.h"

namespace rescue {
struct RescueRequest {
    int id = 0;
    int reportTime = 0;
    int locationIndex = NO_INDEX;
    Category category = Category::Medical;
    int urgency = 1;
    int durationSteps = 0;
    int fileOrder = 0;
    RequestState state = RequestState::Future;
    int assignedRobotIndex = NO_INDEX;
    int workStepsRemaining = 0;
    int firstArrivalTime = NO_INDEX;
    int completionTime = NO_INDEX;
};
// Lifecycle operations must update both the request and its robot atomically.
bool isTerminal(RequestState state);
} // namespace rescue
