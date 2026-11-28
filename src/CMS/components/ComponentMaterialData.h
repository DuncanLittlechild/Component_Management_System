#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMATERIALDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMATERIALDATA_H
#include "../checking_strategy/StressLevel.h"

/*
Interface used to store material data for each component
*/
struct ComponentMaterialData {
    ComponentMaterialData() = delete;
    constexpr ComponentMaterialData(
        StressPressureMap g_levelToPa,
        StressCycleMap g_maxCycles,
        double g_criticalCrackSizeMm,
        double g_minCrackSizeMm,
        double g_c,
        double g_m
    )
        : levelToPa{std::move(g_levelToPa)}
        , maxCycles{g_maxCycles}
        , criticalCrackSizeMm{g_criticalCrackSizeMm}
        , minCrackSizeMm{g_minCrackSizeMm}
        , c{g_c}
        , m {g_m}
    {}
    // StressStrategy
    const StressPressureMap levelToPa;
    const StressCycleMap maxCycles;
    // CrackStrategy
    const double criticalCrackSizeMm;
    const double minCrackSizeMm;
    const double c;
    const double m;
};


#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMATERIALDATA_H
