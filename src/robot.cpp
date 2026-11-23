#include "robot.h"

bool canServe(int c, int q) {
    if(c==CAPABILITY_GENERAL) return true;
    return (c==CAPABILITY_MEDICAL && q==CATEGORY_MEDICAL) ||
           (c==CAPABILITY_FIRE && q==CATEGORY_FIRE) ||
           (c==CAPABILITY_SUPPLY && q==CATEGORY_SUPPLY) ||
           (c==CAPABILITY_SEARCH && q==CATEGORY_SEARCH);
}
