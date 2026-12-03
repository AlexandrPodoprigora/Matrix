#ifndef APP_MANAGER_H
#define APP_MANAGER_H

#include <cstddef>
#include <memory>
#include <vector>

#include "line.h"
#include "explosion.h"

// Параметры запуска программы
struct Params {
    int frequency = 3;              // линий в секунду (1-30)
    int speed = 15;                 // символов в секунду (1-30)
    int length = 15;                // длина линии в символах (1-30)
    bool epilepsy = false;          // режим эпилепсии
    int explosionProbability = 100; // вероятность взрыва (1-1000)
    int minExplosionRadius = 1;     // минимальный радиус (1-10)
    int maxExplosionRadius = 3;     // максимальный радиус (1-10)
};

class AppManager {
public:
    explicit AppManager(const Params& params);
    void run();

private:
    static constexpr long long WINDOW_MS = 1000;

    Params params_;
    int boardWidth_ = 0;
    int boardHeight_ = 0;

    std::vector<std::unique_ptr<Line>> lines_;
    std::vector<std::unique_ptr<Explosion>> explosions_;

    std::vector<long long> spawnTimes_;
    std::size_t nextSpawnIndex_ = 0;
    long long windowStartMs_ = 0;

    void planSpawnWindow(long long windowStartMs);
    void spawnDueLines(long long currentTimeMs);
    void updateLines(long long currentTimeMs);
    void updateExplosions(long long currentTimeMs);
    void removeFinishedLines();
    void removeFinishedExplosions();
};

#endif
