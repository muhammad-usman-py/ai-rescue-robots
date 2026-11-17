#pragma once
#include "types.h"
namespace rescue {
struct Event {
    int time=0;
    EventType type=EventType::Block;
    int targetIndex=NO_INDEX, value=0, fileOrder=0;
};
}
