#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEPRIORITY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEPRIORITY_H
#include "CMS/components/ComponentID.h"
#include <array>
#include <string>
/*
Stores data about the priority of the maintenance.
This is used to inform a number of things in alert
emission, and therefore needs to store all relevant
information about the alert
*/
namespace MaintenancePriority{
    enum Type {
        NONE,
        ROUTINE,
        MED,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
        PRIORITY_MAX = CRITICAL,
        PRIORITY_MIN = ROUTINE
    };
};


constexpr std::array<std::string, MaintenancePriority::PRIORITY_COUNT>
MAINTENANCEPRIORITYSTRINGS {{
    "NONE",
    "ROUTINE",
    "MED",
    "HIGH",
    "VERY_HIGH",
    "CRITICAL"
}};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEPRIORITY_H
