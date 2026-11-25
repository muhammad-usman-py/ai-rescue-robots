#include "environment.h"
#include <ostream>

using namespace std;

void Environment::clearAdjacency() noexcept {
    for(int i=0;i<neighbors.size();++i) {
        NeighborNode* node=neighbors[i];
        while(node) {
            NeighborNode* next=node->next;
            delete node;
            node=next;
        }
        neighbors[i]=nullptr;
    }
}

Environment::~Environment() {
    clearAdjacency();
}

void Environment::swap(Environment& other) noexcept {
    locations.swap(other.locations);
    connections.swap(other.connections);
    neighbors.swap(other.neighbors);

    int old=revision;
    revision=other.revision;
    other.revision=old;
}

void Environment::buildAdjacency() {
    clearAdjacency();
    neighbors.reset(locations.size());

    for(int i=0;i<connections.size();++i) {
        const Connection& c=connections[i];
        neighbors[c.fromIndex]=new NeighborNode{c.toIndex,i,neighbors[c.fromIndex]};
        neighbors[c.toIndex]=new NeighborNode{c.fromIndex,i,neighbors[c.toIndex]};
    }
}

int Environment::findLocationIndex(int id) const {
    for(int i=0;i<locations.size();++i)
        if(locations[i].id==id)
            return i;

    return NO_INDEX;
}

int Environment::findConnectionIndex(int id) const {
    for(int i=0;i<connections.size();++i)
        if(connections[i].id==id)
            return i;

    return NO_INDEX;
}

void Environment::print(ostream& out) const {
    out << "LOCATIONS " << locations.size() << '\n';
    for(int i=0;i<locations.size();++i) {
        const Location& l=locations[i];
        out << l.id << ' ' << l.name << ' ' << locationTypeName(l.type);
        if(l.type==LOCATION_CHARGING)
            out << (l.stationOnline?" UP":" DOWN");
        out << '\n';
    }

    out << "CONNECTIONS " << connections.size() << '\n';
    for(int i=0;i<connections.size();++i) {
        const Connection& c=connections[i];
        out << c.id << ' ' << locations[c.fromIndex].id << ' ' << locations[c.toIndex].id
            << ' ' << c.cost << ' ' << (c.open?"OPEN":"BLOCKED") << '\n';
    }
}