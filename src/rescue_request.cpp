#include "rescue_request.h"
namespace rescue {
bool isTerminal(RequestState state) {
    return state==RequestState::Completed || state==RequestState::Failed;
}
}
