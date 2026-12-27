#include "cour.h"

// Rapproche deux bords opposes de `pas` chacun, sans que la distance
// qui les separe passe sous `minimum`.
static void rapprocher(float &a, float &b, float pas, float minimum)
{
    if (b - a - 2.f * pas >= minimum)
    {
        a += pas;
        b -= pas;
    }
    else
    {
        const float centre = (a + b) / 2.f;
        a = centre - minimum / 2.f;
        b = centre + minimum / 2.f;
    }
}

Cour::Cour(float largeurCour, float hauteurCour, float tailleMinimale)
    : gauche(0.f), haut(0.f), droite(largeurCour), bas(hauteurCour), minimum(tailleMinimale)
{
    if (droite <= 0.f) droite = 1.f;
    if (bas <= 0.f) bas = 1.f;
    if (minimum > droite) minimum = droite;
    if (minimum > bas) minimum = bas;
}

float Cour::getGauche() const { return gauche; }
float Cour::getHaut() const { return haut; }
float Cour::getDroite() const { return droite; }
float Cour::getBas() const { return bas; }
float Cour::getLargeur() const { return droite - gauche; }
float Cour::getHauteur() const { return bas - haut; }

void Cour::retrecir(float pixels)
{
    if (pixels <= 0.f) return;
    rapprocher(gauche, droite, pixels, minimum);
    rapprocher(haut, bas, pixels, minimum);
}

bool Cour::contient(float x, float y, float rayon) const
{
    return ecart(x, y, rayon) == 0.f;
}

float Cour::ecart(float x, float y, float rayon) const
{
    float ex = 0.f, ey = 0.f;
    if (x < gauche + rayon)      ex = gauche + rayon - x;
    else if (x > droite - rayon) ex = x - (droite - rayon);
    if (y < haut + rayon)        ey = haut + rayon - y;
    else if (y > bas - rayon)    ey = y - (bas - rayon);
    return ex > ey ? ex : ey;
}

void Cour::restaurer(float nouvGauche, float nouvHaut, float nouvDroite, float nouvBas)
{
    gauche = nouvGauche;
    haut = nouvHaut;
    droite = nouvDroite;
    bas = nouvBas;
}