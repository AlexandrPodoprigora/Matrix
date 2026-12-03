#ifndef EXPLOSION_H
#define EXPLOSION_H

#include <vector>

#include "figure.h"

class Explosion : public Figure {
public:
    Explosion(int centerX, int centerY, int minRadius, int maxRadius,
              long long startTimeMs);
    ~Explosion() override;

    void update(long long currentTimeMs);
    bool isFinished() const;

    void draw() const override;
    void erase() const override;

private:
    struct Particle {
        int x;
        int y;
        char glyph;
        int color;
    };

    int centerX_;
    int centerY_;
    int minRadius_;
    int maxRadius_;
    int currentRadius_;
    int boardWidth_;
    int boardHeight_;
    long long nextStageTimeMs_;
    bool finished_;
    std::vector<Particle> particles_;

    void buildStage();
    static char randomGlyph();
};

#endif
