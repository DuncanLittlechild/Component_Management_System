#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOME_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOME_H

#include <sstream>
#include <string>
#include "CMS/checking_strategy/MaintenancePriority.h"
/*
Records data about the outcome of a check to be passed to the alert system
*/
class AlertData {
public:
    AlertData() = delete;
    AlertData(
        MaintenancePriority::Type g_priority,
        const std::string& name
    )
        : priority{g_priority}
        , message{[&name, &g_priority]()-> std::string{
            std::stringstream messageStream;
            messageStream << "Alert! " << name << " needs maintenance. Priority: ";
            messageStream << MAINTENANCEPRIORITYSTRINGS[g_priority] << ".\n";
            return messageStream.str();
        }()}

    {}

    const MaintenancePriority::Type priority;
    const std::string               message;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOME_H
