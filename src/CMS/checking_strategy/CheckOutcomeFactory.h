#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOMEFACTORY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOMEFACTORY_H
#include "CheckOutcome.h"
#include <memory>
/*
Creates checkoutcomes following maintenance cycles.
Should be one of these for each Checking strategy
*/
class CheckOutcomeFactory {
public:
    virtual ~CheckOutcomeFactory() = default;
    virtual std::unique_ptr<CheckOutcome> Create() = 0;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOMEFACTORY_H
