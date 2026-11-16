#pragma once

namespace rescue {
constexpr int NO_INDEX = -1;
// Bounded text is a starter choice, not a restriction in the assignment.
// Loader must reject oversized tokens safely; never truncate silently.
constexpr int TEXT_CAPACITY = 128;
enum class LocationType { Junction, Building, Hospital, Depot, Charging, Command };
enum class Capability { Medical, Fire, Supply, Search, General };
enum class Category { Medical, Fire, Supply, Search };
enum class RobotState { Available, Travelling, Performing, Returning, Recharging, Offline };
enum class RequestState { Future, Pending, Assigned, InProgress, Completed, Failed };
enum class EventType { Block, Unblock, StationDown, StationUp, SetUrgency, RobotOffline, RobotOnline };

struct Parameters {
    int maxSteps = 0;
    double speed = 0;
    double batteryPerCostUnit = 0;
    double batteryPerWorkStep = 0;
    double rechargePerStep = 0;
};
} // namespace rescue
