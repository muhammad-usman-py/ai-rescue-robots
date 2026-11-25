#include "scenario.h"

void Scenario::swap(Scenario& other) noexcept {
    for(int i=0;i<TEXT_CAPACITY;++i) { 
        char c=name[i]; 
        name[i]=other.name[i]; 
        other.name[i]=c; 
    }
    Parameters p=parameters; 
    parameters=other.parameters; 
    other.parameters=p;
    environment.swap(other.environment); 
    robots.swap(other.robots); 
    requests.swap(other.requests);
    events.swap(other.events); 
    arrivalOrder.swap(other.arrivalOrder); 
    eventOrder.swap(other.eventOrder);
}
int Scenario::findRobotIndex(int id) const {
    for(int i=0;i<robots.size();++i) {
        if(robots[i].id==id) {
            return i;
        }
    }
    return NO_INDEX;
}
int Scenario::findRequestIndex(int id) const {
    for(int i=0;i<requests.size();++i) {
        if(requests[i].id==id) {
            return i;
        }
    }
    return NO_INDEX;
}
void Scenario::sortDueRecords() {
    
    arrivalOrder.reset(requests.size()); 
    eventOrder.reset(events.size());
    
    for(int i=0;i<requests.size();++i) {
        int j=i;
        while(j>0 && requests[arrivalOrder[j-1]].reportTime>requests[i].reportTime) {
            arrivalOrder[j]=arrivalOrder[j-1]; --j;
        }
        arrivalOrder[j]=i;
    }
    for(int i=0;i<events.size();++i) {
        int j=i;
        while(j>0 && events[eventOrder[j-1]].time>events[i].time) {
            eventOrder[j]=eventOrder[j-1]; --j;
        }
        eventOrder[j]=i;
    }
}
