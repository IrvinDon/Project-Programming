#include "ReglesDeplacement.h"
#include <iostream>

bool peutEntrerDansZone(bool isHunter, const Zone& zone)
{
    if (zone.type == 1)
    {
        if (isHunter)
        {
            std::cout << "Le chasseur ne peut pas entrer dans un passage étroit.\n";
            return false;
        }
    }


    return true;
}