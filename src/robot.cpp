#include "robot.h"

bool canServe(int c, int q) 
{
    if(c==CAPABILITY_GENERAL) // General capability can serve any category
      return true;
      
      // Check specific capability-category pairs
    return (c==CAPABILITY_MEDICAL && q==CATEGORY_MEDICAL) || // Medical capability can serve medical category
           (c==CAPABILITY_FIRE && q==CATEGORY_FIRE) || // Fire capability can serve fire category
           (c==CAPABILITY_SUPPLY && q==CATEGORY_SUPPLY) || // Supply capability can serve supply category
           (c==CAPABILITY_SEARCH && q==CATEGORY_SEARCH); // Search capability can serve search category
}
