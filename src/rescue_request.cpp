#include "rescue_request.h"

bool isTerminal(int state) {
    return state==REQUEST_COMPLETED || state==REQUEST_FAILED;
}
