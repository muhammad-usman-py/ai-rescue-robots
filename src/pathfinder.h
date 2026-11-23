#pragma once
#include "environment.h"

struct RouteMap {
    Array<double> distance;
    Array<int> predecessorLocation, predecessorConnection, charger;
    void reset(int n);
};
class Pathfinder {
    void solve(const Environment& env, RouteMap& map) const;
public:
    void shortestPaths(const Environment& env, int source, RouteMap& map) const;
    
    void chargerPaths(const Environment& env, RouteMap& map) const;
    int reconstruct(const Environment& env, const RouteMap& map, int source,
                    int target, Array<int>& roads) const;
};
