#include <cstdlib>
#include <cmath>

#include "explosion.h"
#include "console.h"

Explosion::Explosion(int centerX, int centerY, int minRadius, int maxRadius,
                     long long startTimeMs)
    : centerX_(centerX), centerY_(centerY),
      minRadius_(minRadius), maxRadius_(maxRadius),
      currentRadius_(minRadius),
      boardWidth_(Console::getWidth()), boardHeight_(Console::getHeight()),
      nextStageTimeMs_(startTimeMs + 500), finished_(false) {
    buildStage();
}

Explosion::~Explosion() {
    erase();
}

void Explosion::update(long long currentTimeMs) {
    while (!finished_ && currentTimeMs >= nextStageTimeMs_) {
        erase();

        if (currentRadius_ >= maxRadius_) {
            finished_ = true;
            return;
        }

        ++currentRadius_;
        buildStage();
        nextStageTimeMs_ += 500; // 2 стадии в секунду
    }
}

bool Explosion::isFinished() const { return finished_; }

void Explosion::draw() const {
    for (const auto& p : particles_) {
        Console::putChar(p.x, p.y, p.glyph, p.color);
    }
}

void Explosion::erase() const {
    for (const auto& p : particles_) {
        Console::eraseChar(p.x, p.y);
    }
}

void Explosion::buildStage() {
    particles_.clear();

    // Простая форма из ТЗ — контур ромба.
    // Для каждой строки выполняется |dx| + |dy| == currentRadius_.
    for (int dy = -currentRadius_; dy <= currentRadius_; ++dy) {
        const int dx = currentRadius_ - std::abs(dy);
        const int y = centerY_ + dy;
        if (y < 0 || y >= boardHeight_) continue;

        const int leftX = centerX_ - dx;
        const int rightX = centerX_ + dx;

        if (leftX >= 0 && leftX < boardWidth_) {
            particles_.push_back({leftX, y, randomGlyph(), Console::randomBrightColor()});
        }

        // На верхней и нижней вершинах dx == 0, поэтому точка одна.
        if (dx != 0 && rightX >= 0 && rightX < boardWidth_) {
            particles_.push_back({rightX, y, randomGlyph(), Console::randomBrightColor()});
        }
    }

    draw();
}

char Explosion::randomGlyph() {
    static const char glyphs[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ*+-/=.@#%";
    int count = static_cast<int>(sizeof(glyphs) - 1);
    return glyphs[std::rand() % count];
}
