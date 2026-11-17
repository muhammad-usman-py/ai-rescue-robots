#pragma once
#include <fstream>
namespace rescue {
class EventLogger {
    std::ofstream stream_;
    void quoted(const char* value);
public:
    void open(const char* path);
    void record(int tick,const char* type,int robot=-1,int request=-1,int location=-1,int road=-1,
                const char* before="",const char* after="",double value=0,double battery=-1,
                const char* reason="");
    void flush();
};
}
