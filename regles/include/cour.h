#ifndef COUR_H
#define COUR_H

// La cour : le terrain de jeu. Elle RETRECIT au fil du temps (contrainte de conception).
// Ce fichier n'inclut rien du moteur : le test console peut l'utiliser sans fenetre.
class Cour
{
public:
    Cour(float largeur, float hauteur, float tailleMinimale = 200.f);

    float getGauche() const;
    float getHaut() const;
    float getDroite() const;
    float getBas() const;
    float getLargeur() const;
    float getHauteur() const;

    // Chaque bord avance de `pixels` vers le centre, sans passer sous la taille minimale.
    void retrecir(float pixels);

    // Vrai si un disque de ce rayon, centre en (x, y), est entierement dans la cour.
    bool contient(float x, float y, float rayon = 0.f) const;

    // 0 si le disque est dans la cour, sinon de combien de pixels il depasse.
    float ecart(float x, float y, float rayon) const;

    // Remet la cour dans un etat connu (utilise pour relire une sauvegarde).
    void restaurer(float nouvGauche, float nouvHaut, float nouvDroite, float nouvBas);

private:
    float gauche, haut, droite, bas;
    float minimum;
};

#endif