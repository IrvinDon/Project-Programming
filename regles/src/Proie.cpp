// include/Proie.h
#include "proie.h"

Proie::Proie(float startX, float startY, float maxSouffle)
    : x(startX), y(startY), camp(Camp::Proie),
      souffleMax(maxSouffle), souffle(maxSouffle)
{
}
float Proie::getX() const { return x; }
float Proie::getY() const { return y; }
Camp  Proie::getCamp() const { return camp; }
float Proie::getSouffle() const { return souffle; }
void Proie::deplacer(float dx, float dy) {
    if (souffle <= 0) return;
    x += dx;
    y += dy;
    souffle -= 1.0f;
    if (souffle < 0) souffle = 0;
}

void Proie::recupererSouffle(float quantite) {
    souffle += quantite;
    if (souffle > souffleMax) souffle = souffleMax;
}

void Proie::etretouchee() {
    camp = Camp::Chasseur;
}
float Proie::getSouffleMax() const { return souffleMax; }

void Proie::restaurer(float nouveauX, float nouveauY, float nouveauMax, float nouveauSouffle, Camp nouveauCamp)
{
    x = nouveauX;
    y = nouveauY;
    souffleMax = nouveauMax;
    souffle = nouveauSouffle;
    camp = nouveauCamp;
}