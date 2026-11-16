#include "dispatcher.h"
#include <stdexcept>
namespace rescue {
void Dispatcher::assign(Scenario&, PendingQueue (&)[5], int, EventLogger&) {
    // TODO: implement robot assignment; see docs/IMPLEMENTATION_PLAN.md.
    throw std::logic_error("Not implemented: robot assignment");
}
} // namespace rescue
