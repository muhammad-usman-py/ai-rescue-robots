#include "scenario.h"
namespace rescue {
Scenario::~Scenario() {
    delete[] robots;
    delete[] requests;
    delete[] events;
}
} // namespace rescue
