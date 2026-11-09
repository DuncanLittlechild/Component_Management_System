#include "CrackData.h"

void CrackData::AddCrack(double size, int h)
{
    cracks.emplace_back(size, h);
}

void CrackData::UpdateTimeH(int h)
{
    for (auto& crack : cracks)
    {
        crack.UpdateHoursSinceObserved(h);
    }
}