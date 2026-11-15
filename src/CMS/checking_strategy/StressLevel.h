#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSLEVEL_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSLEVEL_H
#include <algorithm>
#include <array>
#include <cassert>
#include <cctype>
#include <string>
/*
Used to store the stress a component has been under
in a stress event. Must be converted from a level
measured in pascals into this enum by components
*/

// Enum class means that the enum is not automatically
// namespaced, and does not impplicitly convert to
// the underlying type
namespace StressLevel{
    enum Type {
        MIN,
        LOW,
        MED,
        HIGH,
        CRITICAL,
        STRESSLEVEL_COUNT,
        MIN_STRESSLEVEL = MIN,
        MAX_STRESSLEVEL = CRITICAL
    };
};


constexpr std::array<std::string, StressLevel::STRESSLEVEL_COUNT>
STRESSLEVELSTRINGS {{
    "MIN",
    "LOW",
    "MED",
    "HIGH",
    "CRITICAL"
}};


using StressPressureMap = std::array<double, StressLevel::STRESSLEVEL_COUNT>;
using StressCycleMap = std::array<int, StressLevel::STRESSLEVEL_COUNT>;

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSLEVEL_H
