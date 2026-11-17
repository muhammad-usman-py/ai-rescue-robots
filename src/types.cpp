#include "types.h"
namespace rescue {
const char* name(LocationType v) {
    switch(v) { case LocationType::Junction:return "JUNCTION"; case LocationType::Building:return "BUILDING";
    case LocationType::Hospital:return "HOSPITAL"; case LocationType::Depot:return "DEPOT";
    case LocationType::Charging:return "CHARGING"; case LocationType::Command:return "COMMAND"; } return "INVALID";
}
const char* name(Capability v) {
    switch(v) { case Capability::Medical:return "MEDICAL"; case Capability::Fire:return "FIRE";
    case Capability::Supply:return "SUPPLY"; case Capability::Search:return "SEARCH";
    case Capability::General:return "GENERAL"; } return "INVALID";
}
const char* name(Category v) {
    switch(v) { case Category::Medical:return "MEDICAL"; case Category::Fire:return "FIRE";
    case Category::Supply:return "SUPPLY"; case Category::Search:return "SEARCH"; } return "INVALID";
}
const char* name(RobotState v) {
    switch(v) { case RobotState::Available:return "AVAILABLE"; case RobotState::Travelling:return "TRAVELLING";
    case RobotState::Performing:return "PERFORMING"; case RobotState::Returning:return "RETURNING";
    case RobotState::Recharging:return "RECHARGING"; case RobotState::Offline:return "OFFLINE"; } return "INVALID";
}
const char* name(RequestState v) {
    switch(v) { case RequestState::Future:return "FUTURE"; case RequestState::Pending:return "PENDING";
    case RequestState::Assigned:return "ASSIGNED"; case RequestState::InProgress:return "IN_PROGRESS";
    case RequestState::Completed:return "COMPLETED"; case RequestState::Failed:return "FAILED"; } return "INVALID";
}
const char* name(EventType v) {
    switch(v) { case EventType::Block:return "BLOCK"; case EventType::Unblock:return "UNBLOCK";
    case EventType::StationDown:return "STATION_DOWN"; case EventType::StationUp:return "STATION_UP";
    case EventType::SetUrgency:return "SET_URGENCY"; case EventType::RobotOffline:return "ROBOT_OFFLINE";
    case EventType::RobotOnline:return "ROBOT_ONLINE"; } return "INVALID";
}
}
