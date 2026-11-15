#include "ComponentData.h"
void ComponentData::PopulateCheckingStrategy (CheckingStrategy* cStrat) 
{ 
    if(matData && cStrat) cStrat->PopulateMaterialDataFields(*matData); 
    else if (!matData) throw std::runtime_error("Tried to initialise checking strategy with null material data");
    else throw std::runtime_error("Tried to initialise null checking strategy"); 
}