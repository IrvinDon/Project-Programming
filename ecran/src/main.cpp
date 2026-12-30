#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKWindow/Core/NkMain.h"
#include "proie.h"
#include "cour.h"
#include "partie.h"
#include "sauvegarde.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

namespace
{
    constexpr float32 kRayon          = 18.f;
    constexpr float32 kVitesse        = 220.f;   // pixels par seconde
    constexpr float32 kSouffleMax     = 300.f;
    constexpr float32 kLargeurCour    = 960.f;
    constexpr float32 kHauteurCour    = 540.f;
    constexpr float32 kTailleMin      = 260.f;
    constexpr float32 kRetrecissement = 6.f;     // pixels par seconde, par bord
    constexpr float32 kDureeVictoire  = 60.f;    // secondes a survivre pour gagner
    constexpr const char *kFichier    = "sauvegarde.txt";

    struct Obstacle
    {
        float32 x;
        float32 y;
        float32 largeur;
        float32 hauteur;
    };

    // Passages etroits : la proie peut passer autour/entre, le chasseur est bloque.
    constexpr Obstacle kObstacles[] = {
        {300.f, 210.f, 46.f, 120.f},
        {614.f, 210.f, 46.f, 120.f},
        {430.f, 70.f, 100.f, 36.f},    // degage de (480, 140)
        {430.f, 394.f, 100.f, 36.f},
    };

    bool EstChasseur(const Proie &p)
    {
        return p.getCamp() == Camp::Chasseur;
    }

    bool BloqueChasseur(float32 x, float32 y, float32 rayon)
    {
        for (const auto &obs : kObstacles)
        {
            const float32 procheX = (x < obs.x) ? obs.x : ((x > obs.x + obs.largeur) ? (obs.x + obs.largeur) : x);
            const float32 procheY = (y < obs.y) ? obs.y : ((y > obs.y + obs.hauteur) ? (obs.y + obs.hauteur) : y);
            const float32 dx = x - procheX;
            const float32 dy = y - procheY;
            if (dx * dx + dy * dy < rayon * rayon)
            {
                return true;
            }
        }
        return false;
    }

    void ChoisirPasContournement(float32 cx, float32 cy, float32 tx, float32 ty,
                                float32 vitessePas, float32 &outX, float32 &outY)
    {
        outX = 0.f;
        outY = 0.f;

        const float32 dx = tx - cx;
        const float32 dy = ty - cy;
        const float32 dist = std::sqrt(dx * dx + dy * dy);
        if (dist <= 1e-4f)
        {
            return;
        }

        const float32 pas = (dist < vitessePas) ? dist : vitessePas;
        const float32 angleBase = std::atan2(dy, dx);

        // Angles de contournement (direct, puis deviation progressive gauche/droite).
        constexpr float32 kOffsetsRad[] = {
            0.f,
            0.5235988f, -0.5235988f,   // +/- 30 deg
            1.0471976f, -1.0471976f,   // +/- 60 deg
            1.5707963f, -1.5707963f,   // +/- 90 deg
            2.0943951f, -2.0943951f    // +/- 120 deg
        };

        bool trouve = false;
        float32 meilleurDist2 = 0.f;

        for (float32 offset : kOffsetsRad)
        {
            const float32 candX = std::cos(angleBase + offset) * pas;
            const float32 candY = std::sin(angleBase + offset) * pas;
            const float32 nx = cx + candX;
            const float32 ny = cy + candY;

            if (!BloqueChasseur(nx, ny, kRayon))
            {
                const float32 rdx = tx - nx;
                const float32 rdy = ty - ny;
                const float32 d2 = rdx * rdx + rdy * rdy;
                if (!trouve || d2 < meilleurDist2)
                {
                    trouve = true;
                    meilleurDist2 = d2;
                    outX = candX;
                    outY = candY;
                }
                // La direction directe ou quasi directe prioritaire est prise immediatement.
                if (offset == 0.f)
                {
                    return;
                }
            }
        }
    }
}

class JeuDuVirus : public NkCanvasGuiApp
{
public:
    JeuDuVirus()
        : mCour(kLargeurCour, kHauteurCour, kTailleMin),
          mProie(480.f, 400.f, kSouffleMax),
          mChasseur(480.f, 140.f, kSouffleMax),
          mPartie(kDureeVictoire)
    {
        Config().title      = "Le jeu du virus";
        Config().width      = static_cast<uint32>(kLargeurCour);
        Config().height     = static_cast<uint32>(kHauteurCour);
        Config().clearColor = NkColor2D{25, 30, 40, 255};

        mChasseur.etretouchee();   // ce deuxieme objet joue le chasseur
    }

protected:
    bool OnEvent(const NkEvent &event) override
    {
        if (const auto *p = event.As<NkKeyPressEvent>())
        {
            Touche(p->GetKey(), true);
        }
        else if (const auto *r = event.As<NkKeyReleaseEvent>())
        {
            Touche(r->GetKey(), false);
        }
        return false;
    }

    void OnTick(float32 dt) override
    {
        // 1. Mesure du temps d'image : les 60 premieres images sont ignorees.
        const float32 ms = dt * 1000.f;
        mMsDernier = ms;
        ++mImages;
        if (mImages > 60)
        {
            mSommeMs += ms;
            ++mMesures;
            if (mMesures == 1 || ms < mMsMin) { mMsMin = ms; }
            if (ms > mMsMax) { mMsMax = ms; }
            mMsMoy = static_cast<float32>(mSommeMs / mMesures);
        }

        // 2. Fin de partie : plus rien ne bouge.
        if (mPartie.estTerminee())
        {
            return;
        }

        // 3. La contrainte de conception : la cour retrecit.
        mCour.retrecir(kRetrecissement * dt);

        // 4. Deplacement de la proie. On refuse un pas qui l'eloigne de la zone.
        const float32 dx = (mDroite ? 1.f : 0.f) - (mGauche ? 1.f : 0.f);
        const float32 dy = (mBas ? 1.f : 0.f) - (mHaut ? 1.f : 0.f);

        if (dx != 0.f || dy != 0.f)
        {
            float32 pasX = dx * kVitesse * dt;
            float32 pasY = dy * kVitesse * dt;
            const float32 x = mProie.getX();
            const float32 y = mProie.getY();
            const float32 avant = mCour.ecart(x, y, kRayon);
            if (mCour.ecart(x + pasX, y, kRayon) > avant) { pasX = 0.f; }
            if (mCour.ecart(x, y + pasY, kRayon) > avant) { pasY = 0.f; }
            if (pasX != 0.f || pasY != 0.f)
            {
                mProie.deplacer(pasX, pasY);
            }
        }
        else
        {
            mProie.recupererSouffle(15.f * dt);
        }

        // 4b. Poursuite automatique du chasseur avec contournement des obstacles.
        float32 cPasX = 0.f;
        float32 cPasY = 0.f;
        ChoisirPasContournement(mChasseur.getX(), mChasseur.getY(),
                                mProie.getX(), mProie.getY(),
                                kVitesse * 0.6f * dt, cPasX, cPasY);

        if (cPasX != 0.f || cPasY != 0.f)
        {
            mChasseur.deplacer(cPasX, cPasY);
        }
        if (mChasseur.getSouffle() <= 0.f)
        {
            mChasseur.recupererSouffle(30.f * dt);
        }

        // 5. Contact avec le chasseur : la proie est touchee, la partie s'arrete.
        const float32 ex = mProie.getX() - mChasseur.getX();
        const float32 ey = mProie.getY() - mChasseur.getY();
        const bool touchee = !EstChasseur(mProie) && ex * ex + ey * ey < 4.f * kRayon * kRayon;
        if (touchee)
        {
            mProie.etretouchee();
        }
        mPartie.avancer(dt, touchee);
    }

    void OnDraw(nkgui::NkGuiDrawList &dl) override
    {
        const nkgui::NkColor blanc      {240, 240, 240, 255};
        const nkgui::NkColor gris       {60, 66, 80, 255};
        const nkgui::NkColor bleu       {80, 160, 240, 255};
        const nkgui::NkColor rouge      {225, 80, 80, 255};
        const nkgui::NkColor vert       {90, 200, 120, 255};
        const nkgui::NkColor ombre      {0, 0, 0, 150};
        const nkgui::NkColor bordure    {240, 200, 80, 255};
        const nkgui::NkColor obstacleCol{110, 125, 150, 255};

        // La zone de jeu : tout ce qui est hors de la cour est assombri, la bordure est jaune.
        const float32 g = mCour.getGauche(), h = mCour.getHaut();
        const float32 d = mCour.getDroite(), b = mCour.getBas();
        dl.AddRectFilled({0.f, 0.f, kLargeurCour, h}, ombre);
        dl.AddRectFilled({0.f, b, kLargeurCour, kHauteurCour - b}, ombre);
        dl.AddRectFilled({0.f, h, g, b - h}, ombre);
        dl.AddRectFilled({d, h, kLargeurCour - d, b - h}, ombre);
        dl.AddRect({g, h, d - g, b - h}, bordure, 3.f);

        // Obstacles (passages etroits : bloquants pour le chasseur).
        for (const auto &obs : kObstacles)
        {
            dl.AddRectFilled({obs.x, obs.y, obs.largeur, obs.hauteur}, obstacleCol);
            dl.AddRect({obs.x, obs.y, obs.largeur, obs.hauteur}, bordure, 1.5f);
        }

        // Les joueurs.
        dl.AddCircleFilled({mChasseur.getX(), mChasseur.getY()}, kRayon, rouge);
        dl.AddCircleFilled({mProie.getX(), mProie.getY()}, kRayon,
                           EstChasseur(mProie) ? rouge : vert);

        // Le texte et la jauge.
        char ligne[96];
        std::snprintf(ligne, sizeof(ligne), "Souffle : %.0f / %.0f",
                      mProie.getSouffle(), kSouffleMax);
        Text(dl, FontBody(), 20.f, 14.f, ligne, blanc);

        const float32 ratio = mProie.getSouffle() / kSouffleMax;
        dl.AddRectFilled({20.f, 44.f, 200.f, 14.f}, gris, 4.f);
        if (ratio > 0.02f)
        {
            dl.AddRectFilled({20.f, 44.f, 200.f * ratio, 14.f}, bleu, 4.f);
        }

        std::snprintf(ligne, sizeof(ligne), "Zone : %.0f x %.0f",
                      mCour.getLargeur(), mCour.getHauteur());
        Text(dl, FontBody(), 20.f, 76.f, ligne, blanc);

        std::snprintf(ligne, sizeof(ligne), "Image : moy %.2f  min %.2f  max %.2f ms (%u images)",
                      mMsMoy, mMsMin, mMsMax, (unsigned)mMesures);
        Text(dl, FontBody(), 20.f, 104.f, ligne, blanc);

        Text(dl, FontBody(), 20.f, 132.f, mMessage, blanc);

        std::snprintf(ligne, sizeof(ligne), "Score : %.1f s  (victoire a %.0f s)",
                      mPartie.getScore(), mPartie.getDureeVictoire());
        Text(dl, FontBody(), 20.f, 160.f, ligne, blanc);

        if (mCour.ecart(mProie.getX(), mProie.getY(), kRayon) > 0.f && !mPartie.estTerminee())
        {
            Text(dl, FontBody(), 20.f, 470.f, "Hors de la zone : reviens vite !", rouge);
        }
        Text(dl, FontBody(), 20.f, 500.f,
             "Fleches ou ZQSD : bouger   E : enregistrer   L : relire   R : recommencer", blanc);

        // L'ecran de fin de partie.
        if (mPartie.estTerminee())
        {
            const bool gagne = (mPartie.getEtat() == Partie::Etat::Gagnee);
            dl.AddRectFilled({0.f, 0.f, kLargeurCour, kHauteurCour}, ombre);
            Text(dl, FontTitle(), 300.f, 200.f, gagne ? "VICTOIRE !" : "PARTIE TERMINEE",
                 gagne ? vert : rouge);
            std::snprintf(ligne, sizeof(ligne), "Score : %.1f s", mPartie.getScore());
            Text(dl, FontBody(), 300.f, 250.f, ligne, blanc);
            Text(dl, FontBody(), 300.f, 280.f, "R : recommencer    Echap : quitter", blanc);
        }
    }

private:
    void Recommencer()
    {
        mCour.restaurer(0.f, 0.f, kLargeurCour, kHauteurCour);
        mProie.restaurer(480.f, 400.f, kSouffleMax, kSouffleMax, Camp::Proie);
        mChasseur.restaurer(480.f, 140.f, kSouffleMax, kSouffleMax, Camp::Chasseur);
        mPartie.recommencer();
        mMessage = "";
    }

    void Touche(NkKey k, bool appuyee)
    {
        switch (k)
        {
            case NkKey::NK_LEFT:  case NkKey::NK_A: mGauche = appuyee; break;
            case NkKey::NK_RIGHT: case NkKey::NK_D: mDroite = appuyee; break;
            case NkKey::NK_UP:    case NkKey::NK_W: mHaut   = appuyee; break;
            case NkKey::NK_DOWN:  case NkKey::NK_S: mBas    = appuyee; break;
            case NkKey::NK_ESCAPE: if (appuyee) { Quit(); } break;
            case NkKey::NK_R:
                if (appuyee) { Recommencer(); }
                break;
            case NkKey::NK_E:
                if (appuyee)
                {
                    mMessage = Sauvegarde::enregistrer(kFichier, mCour, mProie, mChasseur)
                                   ? "Partie enregistree" : "Echec de l'enregistrement";
                }
                break;
            case NkKey::NK_L:
                if (appuyee)
                {
                    if (Sauvegarde::relire(kFichier, mCour, mProie, mChasseur))
                    {
                        mPartie.recommencer();   // on repart en cours de partie, score a zero
                        mMessage = "Partie relue";
                    }
                    else
                    {
                        mMessage = "Aucune sauvegarde valide";
                    }
                }
                break;
            default: break;
        }
    }

    Cour    mCour;
    Proie   mProie, mChasseur;
    Partie  mPartie;
    bool    mGauche = false, mDroite = false, mHaut = false, mBas = false;
    float32 mMsDernier = 0.f, mMsMoy = 0.f, mMsMin = 0.f, mMsMax = 0.f;
    double  mSommeMs = 0.0;
    uint32  mImages = 0, mMesures = 0;
    const char *mMessage = "";
};

int nkmain(const NkEntryState &state)
{
    return NkCanvasApp::Run<JeuDuVirus>(state);
}