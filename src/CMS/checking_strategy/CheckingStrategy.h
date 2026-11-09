#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H

#include "CMS/maintenance_data/MaintenanceData.h"
#include "CMS/checking_strategy/CheckOutcome.h"
#include "CMS/checking_strategy/CheckOutcomeFactory.h"
#include <memory>
/*
Uses a particular strategy to check if maintenance is needed.

Maintenance data is used to determine this, and if a new strategy is added, maintenance data may need to be expanded
*/
class CheckingStrategy {
public:
    virtual std::unique_ptr<CheckOutcome> 
    MaintenanceAttentionRequired(MaintenanceData&) = 0;
protected:
    std::unique_ptr<CheckOutcomeFactory>
    outcomeFactory {};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKINGSTRATEGY_H
