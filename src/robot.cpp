#include "robot.h"
namespace rescue {
bool canServe(Capability c, Category q) {
    if(c==Capability::General) return true;
    return (c==Capability::Medical && q==Category::Medical) ||
           (c==Capability::Fire && q==Category::Fire) ||
           (c==Capability::Supply && q==Category::Supply) ||
           (c==Capability::Search && q==Category::Search);
}
}
