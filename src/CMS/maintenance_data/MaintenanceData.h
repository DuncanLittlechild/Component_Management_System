#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEDATA_H

/*
Tracks crack grwoth and stress accumulation for a 
component
*/
#include "StressLevel.h"
#include "StressData.h"
#include "CrackData.h"
#include <unordered_map>
class MaintenanceData {
public:
    MaintenanceData() = delete;
    MaintenanceData(
        const std::unordered_map<StressLevel, double>& levelToPa, 
        const std::unordered_map<StressLevel, int>& maxCycles, 
        double criticalStress, double minStress
    )
        : stressData{levelToPa, maxCycles}
        , crackData{criticalStress, minStress}
    {}

    // Resets all maintenancedata to zero for when
    // a component has been replaced
    void Reset();
    // adds a crack with size of nM measured in
    // nm 
    void AddCrack(double nM, int h = 0);
    // Adds a stress event of pa pascals
    void AddStressEvent(double pa);
    // Updates hours since maintenance with h
    // hours
    void UpdateTimeH(int h);

    int GetHoursSinceMaintenance() { return hoursSinceMaintenance; }
private:
    int hoursSinceMaintenance{0};
    StressData stressData;
    CrackData crackData;
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEDATA_H
