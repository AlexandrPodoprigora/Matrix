#ifndef LINE_H
#define LINE_H

#include <deque>
#include <memory>
#include <vector>

#include "figure.h"

class Explosion;

/* Символ: хранит позицию, значение и цвет, умеет рисоваться и стираться. */
class Symbol : public Figure {
public:
    Symbol(int x, int y, char character, int colorCode);

    void draw() const override;
    void erase() const override;
    int  x() const;
    int  y() const;

private:
    int x_, y_;
    char character_;
    int colorCode_;
};

/* Линия: движется справа налево и может терять головной символ при взрыве. */
class Line : public Figure {
public:
    Line(int length, int speed, int boardWidth, int boardHeight,
         bool epilepsy, int explosionProbability,
         int minExplosionRadius, int maxExplosionRadius,
         long long startTimeMs);
    ~Line() override;

    bool isFinished() const;

    // Обновляет линию и при необходимости добавляет взрывы в переданный список.
    void update(long long currentTimeMs, std::vector<std::unique_ptr<Explosion>>& explosions);

    void draw() const override;
    void erase() const override;

private:
    int maxLength_;
    int currentLength_;
    int boardWidth_, boardHeight_;
    int axisExtent_;
    int perpendicularLine_;
    int step_;
    int wholeLength_;
    bool finished_;
    int colorCode_;
    int explosionProbability_;
    int minExplosionRadius_;
    int maxExplosionRadius_;
    long long stepIntervalMs_;
    long long nextStepTimeMs_;
    std::deque<std::unique_ptr<Symbol>> body_;

    void advanceOneStep(long long currentTimeMs,
                        std::vector<std::unique_ptr<Explosion>>& explosions);
    int headPositionAt(int wholeLength) const;
    void coordsFor(int axisPosition, int step, int &x, int &y) const;
    static char randomGlyph();
    bool shouldExplode() const;
};

#endif
