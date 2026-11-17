#pragma once
#include "scenario.h"
namespace rescue {
class ScenarioLoader {
public:
    // Transactional: on error target is unchanged; temporary data cleans itself up.
    void load(const char* path, Scenario& target) const;
};
}
