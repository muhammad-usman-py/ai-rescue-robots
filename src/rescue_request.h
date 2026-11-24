#pragma once
#include "types.h"

struct RescueRequest 
{
    int id=0, reportTime=0, locationIndex=NO_INDEX;
    int category=CATEGORY_MEDICAL;
    int urgency=1, durationSteps=0, fileOrder=0;
    int state=REQUEST_FUTURE;
    int assignedRobotIndex=NO_INDEX, workStepsRemaining=0;
    int firstArrivalTime=NO_INDEX, completionTime=NO_INDEX;
    int assignmentCount=0, releaseCount=0, conflictCount=0;
};
bool isTerminal(int state);
