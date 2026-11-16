#pragma once
#include "scenario.h"
namespace rescue {
class Statistics {
public:
    // TODO: accumulate action-based counters during ticks, not just final states.
    void writeSummary(const Scenario& scenario, const char* path) const;
};
} // namespace rescue
