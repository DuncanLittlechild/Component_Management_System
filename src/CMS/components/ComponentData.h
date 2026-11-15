#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H

/*
Abstract class used to store data held in components
*/
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentID.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../event_recorder/EventRecorder.h"
#include <stdexcept>

class ComponentData {
public:
    virtual ~ComponentData() = default;

    const ComponentMaterialData*    GetMaterialData() const                             { return matData; }
    void                            SetMaterialData(const ComponentMaterialData* mData) { matData = mData; }

    EventRecorder*                  GetEventRecorder()                                  { return eventRecorder; }
    void                            SetEventRecorder(EventRecorder* eRec)               { eventRecorder = eRec; };

    void PopulateCheckingStrategy (CheckingStrategy* cStrat);
    
    virtual void                Update(float s) = 0;
    virtual const std::string   GetName()       = 0;

protected:
    const ComponentMaterialData*    matData         {nullptr};
    EventRecorder*                  eventRecorder   {nullptr};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTDATA_H
