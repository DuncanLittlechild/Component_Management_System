#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKDATA_H

/*
Stores data about all cracks.
*/
#include <vector>
#include "../alerts/AlertData.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "../event_recorder/EventRecorder.h"
#include "Crack.h"

// Crack size/critical crack size needed for alerts at specific 
// priorities
constexpr std::array<double, MaintenancePriority::PRIORITY_COUNT> CRACKMAINTENANCETHRESHOLD {{
    0.0,
    0.6,
    0.7,
    0.8, 
    0.9,
    1.0
}};

class CrackStrategy : public CheckingStrategy {
public:
    void AddStressCycle(const CycleEventData&) override;
    void PopulateMaterialDataFields(const ComponentMaterialData&) override;

    // Adds a crack of size mM to the cracks vector
    void AddCrack(double geometryFactor, double lengthMm);

private:
    // The size a crack needs to be in mM for the 
    // component to critically fail. 
    double criticalCrackSizeMm;
    // Minimum crack size for the initial assumed crack in mM
    double defaultMinCrackSizeMm;
    // Key values for the paris law used to estimate crack growth
    double c;
    double m;
    // Stores cracks
    std::vector<Crack> cracks{};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKDATA_H
