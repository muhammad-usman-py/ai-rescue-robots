#include "types.h"

const char* locationTypeName(int v) {
    switch(v) {
    case LOCATION_JUNCTION:
        return "JUNCTION";
    case LOCATION_BUILDING:
        return "BUILDING";
    case LOCATION_HOSPITAL:
        return "HOSPITAL";
    case LOCATION_DEPOT:
        return "DEPOT";
    case LOCATION_CHARGING:
        return "CHARGING";
    case LOCATION_COMMAND:
        return "COMMAND";
    }
    return "INVALID";
}

const char* capabilityName(int v) {
    switch(v) {
    case CAPABILITY_MEDICAL:
        return "MEDICAL";
    case CAPABILITY_FIRE:
        return "FIRE";
    case CAPABILITY_SUPPLY:
        return "SUPPLY";
    case CAPABILITY_SEARCH:
        return "SEARCH";
    case CAPABILITY_GENERAL:
        return "GENERAL";
    }
    return "INVALID";
}

const char* categoryName(int v) {
    switch(v) {
    case CATEGORY_MEDICAL:
        return "MEDICAL";
    case CATEGORY_FIRE:
        return "FIRE";
    case CATEGORY_SUPPLY:
        return "SUPPLY";
    case CATEGORY_SEARCH:
        return "SEARCH";
    }
    return "INVALID";
}

const char* robotStateName(int v) {
    switch(v) {
    case ROBOT_AVAILABLE:
        return "AVAILABLE";
    case ROBOT_TRAVELLING:
        return "TRAVELLING";
    case ROBOT_PERFORMING:
        return "PERFORMING";
    case ROBOT_RETURNING:
        return "RETURNING";
    case ROBOT_RECHARGING:
        return "RECHARGING";
    case ROBOT_OFFLINE:
        return "OFFLINE";
    }
    return "INVALID";
}

const char* requestStateName(int v) {
    switch(v) {
    case REQUEST_FUTURE:
        return "FUTURE";
    case REQUEST_PENDING:
        return "PENDING";
    case REQUEST_ASSIGNED:
        return "ASSIGNED";
    case REQUEST_IN_PROGRESS:
        return "IN_PROGRESS";
    case REQUEST_COMPLETED:
        return "COMPLETED";
    case REQUEST_FAILED:
        return "FAILED";
    }
    return "INVALID";
}

const char* eventTypeName(int v) {
    switch(v) {
    case EVENT_BLOCK:
        return "BLOCK";
    case EVENT_UNBLOCK:
        return "UNBLOCK";
    case EVENT_STATION_DOWN:
        return "STATION_DOWN";
    case EVENT_STATION_UP:
        return "STATION_UP";
    case EVENT_SET_URGENCY:
        return "SET_URGENCY";
    case EVENT_ROBOT_OFFLINE:
        return "ROBOT_OFFLINE";
    case EVENT_ROBOT_ONLINE:
        return "ROBOT_ONLINE";
    }
    return "INVALID";
}