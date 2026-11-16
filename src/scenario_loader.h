#pragma once
#include "scenario.h"
namespace rescue {
class ScenarioLoader {
public:
    // TODO: parse and validate the complete file; include line number in errors.
    // Target must be fresh. Failed loads must remain safely destructible.
    void load(const char* path, Scenario& target) const;
};
} // namespace rescue
