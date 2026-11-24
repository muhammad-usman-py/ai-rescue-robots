#include "rescue_request.h"

bool isTerminal(int state) 
{
    return (state==REQUEST_COMPLETED || state==REQUEST_FAILED); // Returns true if the request state is either completed or failed, indicating that it has reached a terminal state.
}
