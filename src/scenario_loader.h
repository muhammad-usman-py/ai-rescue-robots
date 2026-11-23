#pragma once
#include "scenario.h"

class ScenarioLoader {
public:
    
    void load(const char* path, Scenario& target) const;
};
