#include "partie.h"

Partie::Partie(float duree)
    : etat(Etat::EnCours), score(0.f), dureeVictoire(duree)
{
}

Partie::Etat Partie::getEtat() const { return etat; }
bool  Partie::estTerminee() const { return etat != Etat::EnCours; }
float Partie::getScore() const { return score; }
float Partie::getDureeVictoire() const { return dureeVictoire; }

void Partie::avancer(float dt, bool touchee)
{
    if (etat != Etat::EnCours) return;

    if (touchee)
    {
        etat = Etat::Perdue;   // la defaite l'emporte sur la victoire
        return;
    }

    if (dt > 0.f) score += dt;
    if (dureeVictoire > 0.f && score >= dureeVictoire)
    {
        etat = Etat::Gagnee;
    }
}

void Partie::recommencer()
{
    etat = Etat::EnCours;
    score = 0.f;
}