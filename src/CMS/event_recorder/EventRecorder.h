#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_EVENTRECORDER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_EVENTRECORDER_H
#include <string>
struct StressEventData {
    const std::string& source{};
    double stress{};
};

struct CycleEventData {
    const std::string& source{};
    double stressMax{};
    double stressMin{};
};

class EventRecorder {
public:
    virtual ~EventRecorder() = default;
    virtual void AddStressEvent(const StressEventData&) = 0;
    virtual void CycleComplete() = 0;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_EVENTRECORDER_H
