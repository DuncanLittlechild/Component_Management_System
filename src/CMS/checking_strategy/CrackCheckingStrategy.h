#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKCHECKINGSTRATEGY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKCHECKINGSTRATEGY_H

#include "CMS/checking_strategy/CheckOutcome.h"
#include "CMS/checking_strategy/CheckOutcomeFactory.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include <memory>

// Creates a checkoutcome pointer for the damage accumulation checking strategy
class CrackOutcomeFactory : public CheckOutcomeFactory {
    std::unique_ptr<CheckOutcome> Create() override;
};

// Checks to see if the component needs maintenane as a result of damage accumulation
class CrackCheckingStrategy : public CheckingStrategy {
public:
    CrackCheckingStrategy()
    {
        outcomeFactory = {std::make_unique<CrackOutcomeFactory>()};
    }

    std::unique_ptr<CheckOutcome> 
    MaintenanceAttentionRequired(MaintenanceData&) override;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKCHECKINGSTRATEGY_H
