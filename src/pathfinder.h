#pragma once
#include "environment.h"
namespace rescue {
class Pathfinder {
public:
    // Caller owns three arrays, each with environment.locationCount entries.
    // TODO: array-based Dijkstra, skip closed roads, deterministic equal-cost ties.
    void shortestPaths(const Environment& environment, int sourceIndex,
                       double* distances, int* predecessorLocations,
                       int* predecessorConnections) const;
    // TODO: reconstruct a route into a caller-owned array, with capacity checks.
};
} // namespace rescue
