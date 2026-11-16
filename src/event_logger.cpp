#include "event_logger.h"
#include <stdexcept>
namespace rescue {
void EventLogger::open(const char*) {
    // TODO: implement log opening; see docs/IMPLEMENTATION_PLAN.md.
    throw std::logic_error("Not implemented: log opening");
}
void EventLogger::record(int, const char*, int, int, const char*, const char*, const char*) {
    // TODO: implement event logging; see docs/IMPLEMENTATION_PLAN.md.
    throw std::logic_error("Not implemented: event logging");
}
} // namespace rescue
