#ifndef PARTIE_H
#define PARTIE_H

// La partie : elle sait si on joue encore, si on a perdu ou gagne, et le score.
// Ce fichier n'inclut rien du moteur : le test console peut l'utiliser sans fenetre.
class Partie
{
public:
    enum class Etat { EnCours, Perdue, Gagnee };

    // dureeVictoire : nombre de secondes a survivre pour gagner (0 = on ne peut pas gagner).
    explicit Partie(float dureeVictoire = 60.f);

    Etat  getEtat() const;
    bool  estTerminee() const;
    float getScore() const;           // secondes survecues
    float getDureeVictoire() const;

    // Fait avancer la partie de dt secondes.
    // touchee = vrai si la proie vient d'etre touchee (la partie est alors perdue).
    // Sans effet quand la partie est deja terminee.
    void avancer(float dt, bool touchee);

    void recommencer();

private:
    Etat  etat;
    float score;
    float dureeVictoire;
};

#endif