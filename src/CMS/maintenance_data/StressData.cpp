#include "StressData.h"
#include "StressLevel.h"

void StressData::AddStressEvent(double stressPa)
{
    StressLevel prevLvl{StressLevel::MIN_STRESSLEVEL};
    StressLevel currentLvl{};
    bool stressAssigned {false};
    for(auto stressLvl : stressLevelToStressPa)
    {
        currentLvl = stressLvl.first;
        if (stressPa < stressLvl.second)
        {
            stressAssigned = true;
            currentLvl = prevLvl;
            break;
        }
    }
    if(!stressAssigned)
    {
        currentLvl = StressLevel::MAX_STRESSLEVEL;
    }

    stressEvents[currentLvl] += 1;
}