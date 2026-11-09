#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSDATA_H
/*
Stores data about all stress events which a component
has experienced
*/
#include <unordered_map>
#include "StressLevel.h"

class StressData {
public:
    // Removes the default constructor
    StressData() = delete;

    StressData(const std::unordered_map<StressLevel, double>& levelToPa, const std::unordered_map<StressLevel, int>& maxCycles)
        : stressLevelToStressPa{levelToPa}
        , maxCyclesPerStressLevel{maxCycles}
    {}
    // Converts the pascals of a stress event to a 
    // stress level and adds a stress event at that 
    // level to stressEvents 
    void AddStressEvent(double);

    const std::unordered_map<StressLevel, int>&
    GetMaxCyclesPerStressLevel() { return maxCyclesPerStressLevel; }
    const std::unordered_map<StressLevel, int>&
    GetStressEvents() { return stressEvents; }
private:
    // Lookup table which converts StressLevel to a 
    // level of stress in Pa. The value records the 
    // lower bound of the stress level which is its 
    // key 
    const std::unordered_map<StressLevel, double> stressLevelToStressPa;
    // The maximum number of cycles a component can 
    // undergo at a particular stress level without 
    // suffering catastrophic failure.
    const std::unordered_map<StressLevel, int> maxCyclesPerStressLevel;
    // Count of stress events at specific stress levels.
    std::unordered_map<StressLevel, int> stressEvents {};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSDATA_H
