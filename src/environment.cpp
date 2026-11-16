#include "environment.h"
#include <stdexcept>
namespace rescue {
Environment::~Environment() {
    if (neighbors != nullptr) {
        for (int i = 0; i < locationCount; ++i) {
            NeighborNode* node = neighbors[i];
            while (node != nullptr) {
                NeighborNode* next = node->next;
                delete node;
                node = next;
            }
        }
    }
    delete[] neighbors;
    delete[] connections;
    delete[] locations;
}
void Environment::buildAdjacency() {
    // TODO: zero-initialize head array; make two nodes per undirected road.
    throw std::logic_error("Not implemented: linked adjacency lists");
}
int Environment::findLocationIndex(int) const {
    throw std::logic_error("Not implemented: location ID lookup");
}
int Environment::findConnectionIndex(int) const {
    throw std::logic_error("Not implemented: connection ID lookup");
}
} // namespace rescue
