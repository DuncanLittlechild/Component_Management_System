#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H

/*
Abstract class used to store data held in components
*/
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentID.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../recorders/EventMediator.h"
#include <stdexcept>

class ComponentData {
public:
    virtual ~ComponentData() = default;

    const ComponentMaterialData*    GetMaterialData() const                             { return matData; }
    void                            SetMaterialData(const ComponentMaterialData* mData) { matData = mData; }

    EventMediator*                  GetEventMediator()                                  { return eventMediator; }
    void                            SetEventMediator(EventMediator* eRec)               { eventMediator = eRec; };
    
    virtual void                Update(float s) = 0;
    virtual const std::string&   GetName()       = 0;

protected:
    const ComponentMaterialData*    matData         {nullptr};
    EventMediator*                  eventMediator   {nullptr};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H
