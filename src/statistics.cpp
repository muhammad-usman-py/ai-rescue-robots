#include "statistics.h"
#include <stdexcept>
namespace rescue {
void Statistics::writeSummary(const Scenario&, const char*) const {
    // TODO: implement simulation statistics; see docs/IMPLEMENTATION_PLAN.md.
    throw std::logic_error("Not implemented: simulation statistics");
}
} // namespace rescue
