#include "LandingGearComponentData.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "../recorders/EventMediator.h"
#include <stdexcept>

namespace LandingGear {
constexpr float TRANSITTIME = 1.0f; // full travel, up -> down or down -> up
 
    // transitProgress is a physical position: 0 = fully up, 1 = fully down.
    // That means a reversed command mid-transit simply runs the other way from
    // wherever the gear currently is.
    
    bool Data::TryExtend()
    {
        if (state == UP)
        {
            state = EXTENDING;
            transitProgress = 0.0f;
            return true;
        }
        else
        {
            return false;
        }
    }
    
    bool Data::TryRetract()
    {
        if(state == DOWN)
        {
            state = RETRACTING;
            transitProgress = 0.0f;
            return true;
        }
        else
        {
            return false;
        }
    }
    
    // s = elapsed time since the last update, in seconds.
    void Data::Update(float s)
    {
        if (state == EXTENDING || state == RETRACTING)
        {
            transitProgress += s;
            if (transitProgress >= TRANSITTIME)
            {
                state = (state == EXTENDING) ? DOWN : UP;
                if (eventMediator) 
                {
                    eventMediator->AddStressEvent({"Landing Gear", 1.0});
                    eventMediator->CycleComplete();
                }
            }
        }
    }
} // namespace
