#pragma once
namespace rescue {
constexpr int NO_INDEX = -1;
constexpr int TEXT_CAPACITY = 128;
constexpr double INF = 1e100;
constexpr double EPS = 1e-8;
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
const char* name(LocationType value);
const char* name(Capability value);
const char* name(Category value);
const char* name(RobotState value);
const char* name(RequestState value);
const char* name(EventType value);
}
