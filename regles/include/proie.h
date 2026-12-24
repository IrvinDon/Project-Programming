#pragma once

enum class Camp { Proie, Chasseur };

class Proie {
private:
    float x, y;
    Camp camp;
    float souffleMax;
    float souffle;

public:
    Proie(float startX, float startY, float maxSouffle);

    float getX() const;
    float getY() const;
    Camp  getCamp() const;
    float getSouffle() const;

    void deplacer(float dx, float dy);
    void recupererSouffle(float quantite);
    void etretouchee();
};