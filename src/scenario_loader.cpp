#include "scenario_loader.h"
#include <stdexcept>
namespace rescue {
void ScenarioLoader::load(const char*, Scenario&) const {
    // TODO: implement scenario parsing and validation; see docs/IMPLEMENTATION_PLAN.md.
    throw std::logic_error("Not implemented: scenario parsing and validation");
}
} // namespace rescue
