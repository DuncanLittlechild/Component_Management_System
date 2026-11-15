#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMATERIALDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMATERIALDATA_H
#include "../checking_strategy/StressLevel.h"

/*
Interface used to store material data for each component
*/
struct ComponentMaterialData {
    // StressStrategy
    StressPressureMap levelToPa;
    StressCycleMap maxCycles;
    // CrackStrategy
    double criticalCrackSizeMm;
    double minCrackSizeMm;
    double c;
    double m;
};


#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMATERIALDATA_H
