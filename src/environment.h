#pragma once
#include "types.h"

namespace rescue {
struct Location {
    int id = 0;
    char name[TEXT_CAPACITY] = {};
    LocationType type = LocationType::Junction;
    bool stationOnline = true; // Relevant only for Charging locations.
};
struct Connection {
    int id = 0;
    int fromIndex = NO_INDEX;
    int toIndex = NO_INDEX;
    double cost = 0;
    bool open = true;
};
struct NeighborNode {
    int locationIndex = NO_INDEX;
    int connectionIndex = NO_INDEX; // Both directions share one Connection.
    NeighborNode* next = nullptr;
};
class Environment {
public:
    Environment() = default;
    ~Environment();
    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;
    void buildAdjacency();
    int findLocationIndex(int id) const;
    int findConnectionIndex(int id) const;
    Location* locations = nullptr;
    Connection* connections = nullptr;
    NeighborNode** neighbors = nullptr;
    int locationCount = 0;
    int connectionCount = 0;
};
} // namespace rescue
