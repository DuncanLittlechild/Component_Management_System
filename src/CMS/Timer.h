#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_TIMER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_TIMER_H
// Keeps track of time for the componentMonitor
class Timer {
public:
    // Updates internal time recorsd with the deltatime each loop
    void UpdateTime(float s) { sCount += s; }
    // Gets the number of hours which have passed since the last time
    // this function was run
    int GetSCount() { return sCount; }
private:
    double sCount {0.0};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_TIMER_H
