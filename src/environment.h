#pragma once
#include "types.h"
#include "array.h"
#include <iosfwd>

struct Location {
    int id = 0;
    char name[TEXT_CAPACITY] = {};
    int type = LOCATION_JUNCTION;
    bool stationOnline = true;
};
struct Connection {
    int id = 0;
    int fromIndex = NO_INDEX;
    int toIndex = NO_INDEX;
    double cost = 0;
    bool open = true;
};
struct NeighborNode {
    int locationIndex;
    int connectionIndex;
    NeighborNode* next;
};
class Environment {
    void clearAdjacency() noexcept;
public:
    Array<Location> locations;
    Array<Connection> connections;
    Array<NeighborNode*> neighbors;
    int revision = 0; 
    Environment() = default;
    ~Environment();
    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;
    void swap(Environment& other) noexcept;
    void buildAdjacency();
    int findLocationIndex(int id) const;
    int findConnectionIndex(int id) const;
    void print(std::ostream& out) const;
};
