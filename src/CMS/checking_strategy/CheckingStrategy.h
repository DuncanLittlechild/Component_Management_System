#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
#include "../recorders/AlertMediator.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../recorders/EventMediator.h"
#include <array>
/*
Uses a particular strategy to check if maintenance is needed.

Maintenance data is used to determine this, and if a new strategy is added, maintenance data may need to be expanded
*/
class CheckingStrategy {
public:
    virtual ~CheckingStrategy() = default;

    virtual void AddStressCycle (const CycleEventData&) = 0;

    // Initialises all variables needed for a particular strategy to work
    virtual void PopulateMaterialDataFields(const ComponentMaterialData&) = 0;

    double GetDamageFactor() { return damageFactor; }

    void SetAlertMediator(AlertMediator* aRec) { alertMediator = aRec; }
    AlertMediator* GetAlertMediator() { return alertMediator; }

    void SetMaintenanceThreshold(const std::array<double, MaintenancePriority::PRIORITY_COUNT>& mThresh) { maintenanceThreshold = &mThresh; }
    const std::array<double, MaintenancePriority::PRIORITY_COUNT>& GetMaintenanceThreshold() { return *maintenanceThreshold; }

    // Uses MaintenanceThreshold to get the maintenance priority given a specific damage factor
    MaintenancePriority::Type GetPriorityFromDFactor(double dFactor);

protected:
    void SetDamageFactor(double dFac) { damageFactor = dFac; }

private:
    double damageFactor{0.0};
    AlertMediator* alertMediator{nullptr};
    const std::array<double, MaintenancePriority::PRIORITY_COUNT>* maintenanceThreshold {nullptr};
};


#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
