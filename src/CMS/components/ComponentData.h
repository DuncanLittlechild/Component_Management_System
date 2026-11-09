#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H

/*
Abstract class used to store data held in components
*/
#include "../maintenance_data/MaintenanceData.h"
#include <unordered_map>

class ComponentData {
public:
    ComponentData() = delete;
    ComponentData(
        const std::unordered_map<StressLevel, double>& levelToPa, 
        const std::unordered_map<StressLevel, int>& maxCycles, 
        double criticalStress, double minStress
    )
        : maintenanceData{levelToPa, maxCycles, criticalStress, minStress}
    {}  
    
    virtual ~ComponentData() = default;

private:
    MaintenanceData maintenanceData;
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H
