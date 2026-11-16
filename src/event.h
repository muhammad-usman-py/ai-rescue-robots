#pragma once
#include "types.h"

namespace rescue {
struct Event {
    int time = 0;
    EventType type = EventType::Block;
    int targetIndex = NO_INDEX; // Resolved against the relevant entity array.
    int value = 0; // New urgency for SetUrgency; unused for other events.
    int fileOrder = 0;
};
} // namespace rescue
