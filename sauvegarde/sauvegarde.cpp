
#include "sauvegarde.h"
#include <fstream>

void enregistrerResultat(int score, const char* resultat)
{
    std::ofstream fichier("scores.txt", std::ios::app);

    if (!fichier)
        return;

    fichier << score << " " << resultat << "\n";
}

int lireMeilleurScore()
{
    std::ifstream fichier("scores.txt");

    int score;
    int meilleur = 0;
    char resultat[30];

    while (fichier >> score >> resultat)
    {
        if (score > meilleur)
            meilleur = score;
    }

    return meilleur;
}
