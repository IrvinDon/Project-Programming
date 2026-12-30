#include <cstdio>
#include "proie.h"
#include <fstream>
#include "sauvegarde.h"
#include "ReglesDeplacement.h"

static int erreurs = 0;

static void verifier(int etape, bool condition, const char* description) {
    if (condition) {
        std::printf("Etape %2d : OK      - %s\n", etape, description);
    } else {
        std::printf("Etape %2d : ERREUR  - %s\n", etape, description);
        erreurs++;
    }
}

int main() {
    Proie p(0.0f, 0.0f, 3.0f);   // position (0,0), souffle max 3

    verifier(1, p.getX() == 0.0f && p.getY() == 0.0f, "position de depart (0,0)");
    verifier(2, p.getCamp() == Camp::Proie,           "camp de depart : proie");
    verifier(3, p.getSouffle() == 3.0f,               "souffle de depart : 3");

    p.deplacer(1.0f, 0.0f);
    verifier(4, p.getX() == 1.0f && p.getY() == 0.0f, "apres deplacement : (1,0)");

    verifier(5, p.getSouffle() == 2.0f,               "un deplacement coute 1 de souffle");

    p.deplacer(0.0f, 1.0f);
    p.deplacer(1.0f, 1.0f);
    verifier(6, p.getX() == 2.0f && p.getY() == 2.0f, "apres 3 deplacements : (2,2)");
    verifier(7, p.getSouffle() == 0.0f,               "souffle epuise : 0");

    p.deplacer(5.0f, 5.0f);
    verifier(8, p.getX() == 2.0f && p.getY() == 2.0f, "sans souffle, la proie ne bouge pas");

    p.recupererSouffle(10.0f);
    verifier(9, p.getSouffle() == 3.0f,               "le souffle ne depasse pas le max");

    p.etretouchee();
    verifier(10, p.getCamp() == Camp::Chasseur,       "touchee : devient chasseur");
    Cour c(100.f, 50.f, 20.f);
    verifier(11, c.contient(50.f, 25.f), "un point central est dans la cour");
    c.retrecir(10.f);
    verifier(12, !c.contient(5.f, 25.f), "apres retrecissement, le bord a avance");
    verifier(13, c.getLargeur() < 100.f, "la largeur a diminue");
    for (int i = 0; i < 100; ++i) c.retrecir(10.f);
    verifier(14, c.getLargeur() >= 20.f && c.getHauteur() >= 20.f, "la cour ne passe jamais sous la taille minimale");
    verifier(15, c.ecart(0.f, 0.f, 0.f) > 0.f, "un point dehors a un ecart positif");

    std::printf("\n%d erreur(s)\n", erreurs);
    return erreurs == 0 ? 0 : 1;
}