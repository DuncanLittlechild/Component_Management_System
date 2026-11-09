#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKDATA_H

/*
Stores data about all cracks.
*/
#include <vector>
#include "Crack.h"

class CrackData {
public:
    CrackData() = delete;
    // Adds a single Crack of minimum size. This 
    // assumes that there is a small crack in every 
    // component, to guide maintenance planning
    CrackData(double criticalSizenM, double defaultMinSizeNm)
        : criticalCrackSizeNm{criticalSizenM}
        , defaultMinCrackSizeNm{defaultMinSizeNm}
    {
        AddCrack(defaultMinSizeNm);
    }
    // Adds a crack of size nM to the cracks vector
    void AddCrack(double nM, int h = 0);
    // Updates age of all cracks by h
    void UpdateTimeH(int h);
private:
    // The size a crack needs to be in nM for the 
    // component to critically fail. 
    const double criticalCrackSizeNm;
    // Minimum crack size for the initial assumed crack in nM
    const double defaultMinCrackSizeNm;
    // Stores cracks
    std::vector<Crack> cracks{};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CRACKDATA_H
