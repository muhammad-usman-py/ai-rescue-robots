#include "rescue_request.h"
#include <stdexcept>
namespace rescue {
bool isTerminal(RequestState) {
    // TODO: implement request lifecycle; see docs/IMPLEMENTATION_PLAN.md.
    throw std::logic_error("Not implemented: request lifecycle");
}
} // namespace rescue
