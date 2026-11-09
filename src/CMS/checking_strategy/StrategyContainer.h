#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_STRATEGYCONTAINER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_STRATEGYCONTAINER_H

#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentData.h"
#include "CMS/maintenance_data/MaintenanceData.h"
#include <memory>
class StrategyContainer {
public:
    std::unique_ptr<CheckOutcome> RunCheckingStrategy(ComponentData&);
private:
    std::vector<std::unique_ptr<CheckingStrategy>> strategies; 
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_STRATEGYCONTAINER_H
