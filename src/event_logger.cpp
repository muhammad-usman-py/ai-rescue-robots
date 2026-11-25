#include "event_logger.h"
#include <iomanip>
#include <locale>
#include <stdexcept>

void EventLogger::open(const char* path) {
    stream_.open(path);
    if (!stream_) {
        throw std::runtime_error("Cannot open event log");
    }
    stream_.imbue(std::locale::classic());
    stream_ << std::setprecision(17);
    stream_ << "tick,event,robot_id,request_id,location_id,road_id,before,after,value,battery,reason\n";
}

void EventLogger::quoted(const char* value) {
    stream_ << '"';
    for (const char* p = value; *p; ++p) {
        if (*p == '"') {
            stream_ << '"';
        }
        stream_ << *p;
    }
    stream_ << '"';
}

void EventLogger::record(int tick, const char* type, int robot, int request, int location, int road,
                         const char* before, const char* after, double value, double battery,
                         const char* reason) {
    if (!stream_.is_open()) {
        return;
    }
    stream_ << tick << ',';
    quoted(type);
    stream_ << ',' << robot << ',' << request << ',' << location << ',' << road << ',';
    quoted(before);
    stream_ << ',';
    quoted(after);
    stream_ << ',' << value << ',' << battery << ',';
    quoted(reason);
    stream_ << '\n';
    if (!stream_) {
        throw std::runtime_error("Event log write failed");
    }
}

void EventLogger::flush() {
    if (stream_.is_open()) {
        stream_.flush();
        if (!stream_) {
            throw std::runtime_error("Event log flush failed");
        }
    }
}