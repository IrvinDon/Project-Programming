#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "proie.h"
#include "cour.h"

// Enregistre et relit l'etat du jeu dans un fichier texte.
class Sauvegarde
{
public:
    // Ecrit l'etat. Vrai si tout s'est bien passe.
    static bool enregistrer(const char *chemin, const Cour &cour,
                            const Proie &proie, const Proie &chasseur);

    static bool relire(const char *chemin, Cour &cour,
                       Proie &proie, Proie &chasseur);
};

#endif