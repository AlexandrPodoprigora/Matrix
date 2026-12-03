#include <cstdlib>

#include "line.h"
#include "console.h"
#include "explosion.h"

Line::Line(int length, int speed, int boardWidth, int boardHeight,
           bool epilepsy, int explosionProbability,
           int minExplosionRadius, int maxExplosionRadius,
           long long startTimeMs)
    : maxLength_(length), currentLength_(length),
      boardWidth_(boardWidth), boardHeight_(boardHeight),
      axisExtent_(boardWidth), perpendicularLine_(0),
      step_(0), wholeLength_(0), finished_(false),
      colorCode_(epilepsy ? Console::randomBrightColor() : Console::Green),
      explosionProbability_(explosionProbability),
      minExplosionRadius_(minExplosionRadius),
      maxExplosionRadius_(maxExplosionRadius),
      stepIntervalMs_(1000 / speed), nextStepTimeMs_(startTimeMs) {
    // Линия движется по горизонтали, а по вертикали делает небольшой "ромб".
    perpendicularLine_ = (boardHeight_ > 2) ? 1 + std::rand() % (boardHeight_ - 2) : 0;
}

Line::~Line() {
    erase();
}

bool Line::isFinished() const { return finished_; }

void Line::update(long long currentTimeMs,
                  std::vector<std::unique_ptr<Explosion>>& explosions) {
    while (!finished_ && currentTimeMs >= nextStepTimeMs_) {
        advanceOneStep(nextStepTimeMs_, explosions);
        nextStepTimeMs_ += stepIntervalMs_;
    }
}

void Line::advanceOneStep(long long currentTimeMs,
                          std::vector<std::unique_ptr<Explosion>>& explosions) {
    if (currentLength_ <= 0) {
        finished_ = true;
        return;
    }

    int headPosition = headPositionAt(wholeLength_);
    if (headPosition >= 0 && headPosition < axisExtent_) {
        int x, y;
        coordsFor(headPosition, step_, x, y);
        body_.push_back(std::make_unique<Symbol>(x, y, randomGlyph(), colorCode_));
        body_.back()->draw();

        if (shouldExplode()) {
            // Взрывается именно головной символ текущего шага.
            body_.back()->erase();
            body_.pop_back();

            explosions.push_back(std::make_unique<Explosion>(
                x, y, minExplosionRadius_, maxExplosionRadius_, currentTimeMs));

            --currentLength_;
            if (currentLength_ <= 0) {
                finished_ = true;
                ++step_;
                return;
            }
        }

        while (static_cast<int>(body_.size()) > currentLength_) {
            body_.front()->erase();
            body_.pop_front();
        }
    }

    ++step_;
    if (step_ % 3 < 2) ++wholeLength_;
    if (wholeLength_ >= axisExtent_ + maxLength_) finished_ = true;
}

void Line::draw() const {
    for (const auto& symbol : body_) {
        if (symbol) symbol->draw();
    }
}

void Line::erase() const {
    for (const auto& symbol : body_) {
        if (symbol) symbol->erase();
    }
}

int Line::headPositionAt(int wholeLength) const { return wholeLength; }

void Line::coordsFor(int axisPosition, int step, int &x, int &y) const {
    x = (boardWidth_ - 1) - axisPosition;
    switch (step % 3) {
        case 0:  y = perpendicularLine_;     break;
        case 1:  y = perpendicularLine_ + 1; break;
        default: y = perpendicularLine_ - 1; break;
    }
    if (y < 0) y = 0;
    if (y >= boardHeight_) y = boardHeight_ - 1;
}

char Line::randomGlyph() {
    static const char glyphs[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ*+-/=.";
    int count = static_cast<int>(sizeof(glyphs) - 1);
    return glyphs[std::rand() % count];
}

bool Line::shouldExplode() const {
    return (std::rand() % 1000) < explosionProbability_;
}

Symbol::Symbol(int x, int y, char character, int colorCode)
    : x_(x), y_(y), character_(character), colorCode_(colorCode) {}

void Symbol::draw() const  { Console::putChar(x_, y_, character_, colorCode_); }
void Symbol::erase() const { Console::eraseChar(x_, y_); }

int Symbol::x() const { return x_; }
int Symbol::y() const { return y_; }
