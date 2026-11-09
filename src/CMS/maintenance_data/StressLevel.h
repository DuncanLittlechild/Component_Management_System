#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSLEVEL_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSLEVEL_H
/*
Used to store the stress a component has been under
in a stress event. Must be converted from a level
measured in pascals into this enum by components
*/

// Enum class means that the enum is not automatically
// namespaced, and does not impplicitly convert to
// the underlying type
enum class StressLevel {
    MIN,
    LOW,
    MED,
    HIGH,
    CRITICAL,
    STRESSLEVEL_COUNT,
    MIN_STRESSLEVEL = MIN,
    MAX_STRESSLEVEL = CRITICAL
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSLEVEL_H
