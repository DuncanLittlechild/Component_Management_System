#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_DAMAGEACCUMULATIONCHECKINGSTRATEGY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_DAMAGEACCUMULATIONCHECKINGSTRATEGY_H
#include "CMS/checking_strategy/CheckOutcome.h"
#include "CMS/checking_strategy/CheckOutcomeFactory.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include <memory>

// Creates a checkoutcome pointer for the damage accumulation checking strategy
class DamageAccumulationOutcomeFactory : public CheckOutcomeFactory {
    std::unique_ptr<CheckOutcome> Create() override;
};

// Checks to see if the component needs maintenane as a result of damage accumulation
class DamageAccumulationCheckingStrategy : public CheckingStrategy {
public:
    DamageAccumulationCheckingStrategy()
    {
        outcomeFactory = {std::make_unique<DamageAccumulationOutcomeFactory>()};
    }

    std::unique_ptr<CheckOutcome> 
    MaintenanceAttentionRequired(MaintenanceData&) override;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_DAMAGEACCUMULATIONCHECKINGSTRATEGY_H
