#ifndef REGLES_DEPLACEMENT_H
#define REGLES_DEPLACEMENT_H

#include <string>


struct Zone {
    int type; 
};


bool peutEntrerDansZone(bool isHunter, const Zone& zone);

#endif