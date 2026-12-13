#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKWindow/Core/NkMain.h"
#include "Proie.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

namespace
{
    constexpr float32 kRayon      = 18.f;
    constexpr float32 kVitesse    = 220.f;   // pixels par seconde
    constexpr float32 kSouffleMax = 300.f;

    bool EstChasseur(const Proie &p)
    {
        return p.getCamp() == Camp::Chasseur;
    }
}

class JeuDuVirus : public NkCanvasGuiApp
{
public:
    JeuDuVirus()
        : mProie(480.f, 400.f, kSouffleMax),
          mChasseur(480.f, 140.f, kSouffleMax)
    {
        Config().title      = "Le jeu du virus - jalon 2";
        Config().width      = 960;
        Config().height     = 540;
        Config().clearColor = NkColor2D{25, 30, 40, 255};

        mChasseur.etretouchee();   // Chasseur!!!!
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
       
        const float32 ms = dt * 1000.f;
        mMsDernier = ms;
        if (mImages > 0)
        {
            mMsMoy = (mImages == 1) ? ms : mMsMoy * 0.95f + ms * 0.05f;
            if (ms > mMsMax) { mMsMax = ms; }
        }
        ++mImages;

       
        const float32 dx = (mDroite ? 1.f : 0.f) - (mGauche ? 1.f : 0.f);
        const float32 dy = (mBas ? 1.f : 0.f) - (mHaut ? 1.f : 0.f);

        if (dx != 0.f || dy != 0.f)
        {
            float32 pasX = dx * kVitesse * dt;
            float32 pasY = dy * kVitesse * dt;
            const float32 nx = mProie.getX() + pasX;
            const float32 ny = mProie.getY() + pasY;
            if (nx < kRayon || nx > (float32)Config().width  - kRayon) { pasX = 0.f; }
            if (ny < kRayon || ny > (float32)Config().height - kRayon) { pasY = 0.f; }
            if (pasX != 0.f || pasY != 0.f)
            {
                mProie.deplacer(pasX, pasY);
            }
        }
        else
        {
            mProie.recupererSouffle(15.f * dt);
        }

        const float32 ex = mProie.getX() - mChasseur.getX();
        const float32 ey = mProie.getY() - mChasseur.getY();
        if (!EstChasseur(mProie) && ex * ex + ey * ey < 4.f * kRayon * kRayon)
        {
            mProie.etretouchee();
        }
    }

    void OnDraw(nkgui::NkGuiDrawList &dl) override
    {
        const nkgui::NkColor blanc{240, 240, 240, 255};
        const nkgui::NkColor gris {60, 66, 80, 255};
        const nkgui::NkColor bleu {80, 160, 240, 255};
        const nkgui::NkColor rouge{225, 80, 80, 255};
        const nkgui::NkColor vert {90, 200, 120, 255};

        dl.AddCircleFilled({mChasseur.getX(), mChasseur.getY()}, kRayon, rouge);
        dl.AddCircleFilled({mProie.getX(), mProie.getY()}, kRayon,
                           EstChasseur(mProie) ? rouge : vert);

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

        std::snprintf(ligne, sizeof(ligne), "Image : %.2f ms  (moy %.2f, max %.2f)",
                      mMsDernier, mMsMoy, mMsMax);
        Text(dl, FontBody(), 20.f, 76.f, ligne, blanc);

        Text(dl, FontBody(), 20.f, 500.f,
             EstChasseur(mProie) ? "Tu es touche : tu deviens chasseur" : "Fuis le chasseur !", blanc);
    }

private:
    void Touche(NkKey k, bool appuyee)
    {
        switch (k)
        {
            case NkKey::NK_LEFT:  case NkKey::NK_A: mGauche = appuyee; break;
            case NkKey::NK_RIGHT: case NkKey::NK_D: mDroite = appuyee; break;
            case NkKey::NK_UP:    case NkKey::NK_W: mHaut   = appuyee; break;
            case NkKey::NK_DOWN:  case NkKey::NK_S: mBas    = appuyee; break;
            case NkKey::NK_ESCAPE: if (appuyee) { Quit(); } break;
            default: break;
        }
    }

    Proie   mProie, mChasseur;
    bool    mGauche = false, mDroite = false, mHaut = false, mBas = false;
    float32 mMsDernier = 0.f, mMsMoy = 0.f, mMsMax = 0.f;
    uint32  mImages = 0;
};

int nkmain(const NkEntryState &state)
{
    return NkCanvasApp::Run<JeuDuVirus>(state);
}