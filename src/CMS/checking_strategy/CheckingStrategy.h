#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
#include "CMS/alerts/AlertManager.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../event_recorder/EventRecorder.h"
#include <vector>
#include <memory>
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

    void SetDamageFactor(double dFac) { damageFactor = dFac; }
    double GetDamageFactor() { return damageFactor; }

    void SetAlertRecorder(AlertRecorder* aRec) { alertRecorder = aRec; }
    AlertRecorder* GetAlertRecorder() { return alertRecorder; }

    void SetMaintenanceThreshold(const std::array<double, MaintenancePriority::PRIORITY_COUNT>& mThresh) { maintenanceThreshold = &mThresh; }
    const std::array<double, MaintenancePriority::PRIORITY_COUNT>& GetMaintenanceThreshold() { return *maintenanceThreshold; }

    // Uses MaintenanceThreshold to get the maintenance priority given a specific damage factor
    MaintenancePriority::Type GetPriorityFromDFactor(double dFactor);

private:
    double damageFactor{0.0};
    AlertRecorder* alertRecorder{nullptr};
    const std::array<double, MaintenancePriority::PRIORITY_COUNT>* maintenanceThreshold {nullptr};
};


#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
