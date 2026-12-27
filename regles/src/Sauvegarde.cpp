#include "sauvegarde.h"
#include <fstream>
#include <string>

namespace
{
    struct DonneesProie
    {
        float x = 0.f, y = 0.f, souffleMax = 0.f, souffle = 0.f;
        int camp = 0;   // 0 = proie, 1 = chasseur
    };

    void ecrireProie(std::ofstream &f, const char *nom, const Proie &p)
    {
        f << nom << ' ' << p.getX() << ' ' << p.getY() << ' '
          << p.getSouffleMax() << ' ' << p.getSouffle() << ' '
          << (p.getCamp() == Camp::Chasseur ? 1 : 0) << '\n';
    }

    bool lireProie(std::ifstream &f, const char *attendu, DonneesProie &d)
    {
        std::string nom;
        if (!(f >> nom >> d.x >> d.y >> d.souffleMax >> d.souffle >> d.camp)) return false;
        if (nom != attendu) return false;
        return d.souffleMax > 0.f
            && d.souffle >= 0.f && d.souffle <= d.souffleMax
            && (d.camp == 0 || d.camp == 1);
    }

    Camp versCamp(int valeur)
    {
        return valeur == 1 ? Camp::Chasseur : Camp::Proie;
    }
}

bool Sauvegarde::enregistrer(const char *chemin, const Cour &cour,
                             const Proie &proie, const Proie &chasseur)
{
    std::ofstream f(chemin);
    if (!f) return false;
    f.precision(9);   // assez de chiffres pour retrouver exactement les memes nombres

    f << "version 1\n";
    f << "cour " << cour.getGauche() << ' ' << cour.getHaut() << ' '
      << cour.getDroite() << ' ' << cour.getBas() << '\n';
    ecrireProie(f, "proie", proie);
    ecrireProie(f, "chasseur", chasseur);

    f.flush();
    return static_cast<bool>(f);
}

bool Sauvegarde::relire(const char *chemin, Cour &cour, Proie &proie, Proie &chasseur)
{
    std::ifstream f(chemin);
    if (!f) return false;

    // On lit TOUT dans des variables temporaires : si quoi que ce soit est
    // invalide, le jeu en cours n'est pas touche.
    std::string mot;
    int version = 0;
    if (!(f >> mot >> version) || mot != "version" || version != 1) return false;

    float g = 0.f, h = 0.f, d = 0.f, b = 0.f;
    if (!(f >> mot >> g >> h >> d >> b) || mot != "cour") return false;
    if (d <= g || b <= h) return false;

    DonneesProie p, c;
    if (!lireProie(f, "proie", p)) return false;
    if (!lireProie(f, "chasseur", c)) return false;

    cour.restaurer(g, h, d, b);
    proie.restaurer(p.x, p.y, p.souffleMax, p.souffle, versCamp(p.camp));
    chasseur.restaurer(c.x, c.y, c.souffleMax, c.souffle, versCamp(c.camp));
    return true;
}