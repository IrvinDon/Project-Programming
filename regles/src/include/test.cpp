#include <cstdio>
#include "Proie.h"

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

    std::printf("\n%d erreur(s)\n", erreurs);
    return erreurs == 0 ? 0 : 1;
}