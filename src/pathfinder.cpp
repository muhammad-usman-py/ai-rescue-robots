#include "pathfinder.h"
#include <stdexcept>

using namespace std;

void RouteMap::reset(int n) {
    distance.reset(n);
    predecessorLocation.reset(n);
    predecessorConnection.reset(n);
    charger.reset(n);

    for(int i=0;i<n;++i) {
        distance[i]=INF;
        predecessorLocation[i]=predecessorConnection[i]=charger[i]=NO_INDEX;
    }
}

void Pathfinder::solve(const Environment& e,RouteMap& m) const {
    const int n=e.locations.size();
    Array<bool> visited(n);

    for(int step=0;step<n;++step) {
        int u=NO_INDEX;

        for(int v=0;v<n;++v)
            if(!visited[v] && m.distance[v]<INF &&
               (u==NO_INDEX || m.distance[v]<m.distance[u] ||
                (m.distance[v]==m.distance[u] && e.locations[v].id<e.locations[u].id)))
                u=v;

        if(u==NO_INDEX)
            break;

        visited[u]=true;

        for(const NeighborNode* edge=e.neighbors[u];edge;edge=edge->next) {
            const Connection& c=e.connections[edge->connectionIndex];
            int v=edge->locationIndex;

            if(!c.open || visited[v])
                continue;

            double candidate=m.distance[u]+c.cost;
            bool better=candidate<m.distance[v];

            if(candidate==m.distance[v]) {
                int oldRoot=m.charger[v], newRoot=m.charger[u];

                if(newRoot!=NO_INDEX && (oldRoot==NO_INDEX ||
                   e.locations[newRoot].id<e.locations[oldRoot].id))
                    better=true;
                else if(newRoot==oldRoot && (m.predecessorConnection[v]==NO_INDEX ||
                        c.id<e.connections[m.predecessorConnection[v]].id))
                    better=true;
            }

            if(better) {
                m.distance[v]=candidate;
                m.predecessorLocation[v]=u;
                m.predecessorConnection[v]=edge->connectionIndex;
                m.charger[v]=m.charger[u];
            }
        }
    }
}

void Pathfinder::shortestPaths(const Environment& e,int source,RouteMap& m) const {
    if(source<0 || source>=e.locations.size())
        throw out_of_range("Invalid route source");

    m.reset(e.locations.size());
    m.distance[source]=0;
    solve(e,m);
}

void Pathfinder::chargerPaths(const Environment& e,RouteMap& m) const {
    m.reset(e.locations.size());

    for(int i=0;i<e.locations.size();++i)
        if(e.locations[i].type==LOCATION_CHARGING && e.locations[i].stationOnline) {
            m.distance[i]=0;
            m.charger[i]=i;
        }

    solve(e,m);
}

int Pathfinder::reconstruct(const Environment& e,const RouteMap& m,int source,int target,Array<int>& roads) const {
    if(source<0 || target<0 || source>=e.locations.size() || target>=e.locations.size())
        throw out_of_range("Invalid route endpoint");

    roads.reset(e.locations.size());
    if(m.distance[target]>=INF)
        return NO_INDEX;

    int length=0;
    for(int v=target;v!=source;v=m.predecessorLocation[v]) {
        if(v<0 || length>=roads.size() || m.predecessorConnection[v]<0)
            throw logic_error("Invalid predecessor chain");

        roads[length++]=m.predecessorConnection[v];
    }

    for(int i=0;i<length/2;++i) {
        int x=roads[i];
        roads[i]=roads[length-1-i];
        roads[length-1-i]=x;
    }

    return length;
}