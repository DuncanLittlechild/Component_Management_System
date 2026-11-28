#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_LANDINGGEARCOMPONENTDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_LANDINGGEARCOMPONENTDATA_H

#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../recorders/EventMediator.h"
#include "ComponentData.h"
// Material and specific data for landing gear component
// TODO: change these to more accurately model the actual landing 
// gear
namespace LandingGear {
    // Material data for maintenance alerts
    constexpr ComponentMaterialData materialData {
        {{
            1.0, // MIN
            2.0, // LOW
            3.0, // MED
            4.0, // HIGH
            5.0  // CRITICAL
        }},
        {{
            16, // MIN
            8,  // LOW
            4,  // MED
            2,  // HIGH
            1    // CRITICAL
        }},
        8.0,
        1.0,
        1.0,
        1.0
    };
    
    class Data : public ComponentData {
    public:
        Data()
        {
            SetMaterialData(&materialData);
        }
        enum State {
            DOWN,
            UP,
            RETRACTING,
            EXTENDING,
            STATE_COUNT
        }; 

        static constexpr std::array<std::string, STATE_COUNT> STATESTRINGS {{
            "DOWN",
            "UP",
            "RETRACTING",
            "EXTENDING"
        }};
        bool TryExtend();
        bool TryRetract();

        void Update(float s) override;
        
        void SetWeightOnWheels(bool w) { weightOnWheels = w; }

        State GetState() { return state; }
    #if PRODUCTION_BUILD == 0
        void SetState(State st) { state = st; }
    #endif

        float GetTransitProgress() { return transitProgress; }

        const std::string& GetName() override { return "Landing Gear"; }

    private:
        State state{DOWN};

        float transitProgress{0.0f};
        bool weightOnWheels{false};
    };
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_LANDINGGEARCOMPONENTDATA_H
