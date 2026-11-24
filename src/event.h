#pragma once
#include "types.h"

struct Event 
{
    int time=0;
    int type=EVENT_BLOCK; //Type of event
    int targetIndex=NO_INDEX, value=0, fileOrder=0;
};
