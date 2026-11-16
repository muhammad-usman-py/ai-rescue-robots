#pragma once
#include <fstream>
namespace rescue {
class EventLogger {
public:
    // TODO: structured CSV, proper escaping, checked open/write failures.
    void open(const char* path);
    void record(int tick, const char* eventType, int robotId, int requestId,
                const char* oldState, const char* newState, const char* reason);
    // Extend record schema to include road/location IDs and numeric energy/cost.
private:
    std::ofstream stream_;
};
} // namespace rescue
