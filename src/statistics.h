#pragma once
#include "scenario.h"
#include <iosfwd>
namespace rescue {
class Statistics {
public:
    void writeSummary(const Scenario& scenario,int ticks,double elapsedSeconds,const char* path) const;
    void printSummary(const Scenario& scenario,int ticks,std::ostream& out) const;
};
}
