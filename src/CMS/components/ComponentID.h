#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTID_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTID_H

using ComponentID = unsigned long;

// Simple function to get a new, unused ID for components
// Max ID is max value for a 64 bit integer
inline ComponentID GetNewComponentID()
{
    static ComponentID idCount {0};
    return idCount++;
}

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTID_H
