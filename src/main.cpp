#include <iostream>
#include <string>
#include <cctype>

#include "console.h"
#include "app_manager.h"

static const int MIN_PARAMETER_VALUE = 1;
static const int MAX_PARAMETER_VALUE = 30;

static bool parseIntInRange(const std::string& text, int low, int high, int& result) {
    if (text.empty()) return false;
    for (char symbol : text) {
        if (!isdigit(static_cast<unsigned char>(symbol))) return false;
    }
    try {
        int value = std::stoi(text);
        if (value < low || value > high) return false;
        result = value;
        return true;
    } catch (...) {
        return false;
    }
}

static bool parseEpilepsyFlag(const std::string& text, bool& result) {
    if (text.size() != 1) return false;
    char symbol = static_cast<char>(toupper(static_cast<unsigned char>(text[0])));
    if (symbol == 'Y') { result = true; return true; }
    if (symbol == 'N') { result = false; return true; }
    return false;
}

static int readIntegerInteractively(const std::string& prompt, int low, int high) {
    std::string input;
    int value = 0;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (parseIntInRange(input, low, high, value)) return value;
        std::cout << "Некорректное значение. Допустимый диапазон: "
                  << low << "-" << high << ".\n";
    }
}

static Params readParamsInteractively() {
    Params params;
    params.frequency = readIntegerInteractively("Введите частоту генерации линий (1-30, линий/сек): ", 1, 30);
    params.speed = readIntegerInteractively("Введите скорость линии (1-30, симв/сек): ", 1, 30);
    params.length = readIntegerInteractively("Введите длину линии (1-30, символов): ", 1, 30);

    std::string input;
    while (true) {
        std::cout << "Включить режим эпилепсии? (Y/N): ";
        std::getline(std::cin, input);
        if (parseEpilepsyFlag(input, params.epilepsy)) break;
        std::cout << "Некорректное значение. Введите Y или N.\n";
    }

    params.explosionProbability = readIntegerInteractively(
        "Введите вероятность взрыва (1-1000): ", 1, 1000);
    params.minExplosionRadius = readIntegerInteractively(
        "Введите минимальный радиус взрыва (1-10): ", 1, 10);

    while (true) {
        params.maxExplosionRadius = readIntegerInteractively(
            "Введите максимальный радиус взрыва (1-10): ", 1, 10);
        if (params.maxExplosionRadius >= params.minExplosionRadius) break;
        std::cout << "Максимальный радиус не может быть меньше минимального.\n";
    }

    return params;
}

static bool readParamsFromCli(int argc, char** argv, Params& params) {
    if (argc != 8) return false;
    if (!parseIntInRange(argv[1], 1, 30, params.frequency)) return false;
    if (!parseIntInRange(argv[2], 1, 30, params.speed)) return false;
    if (!parseIntInRange(argv[3], 1, 30, params.length)) return false;
    if (!parseEpilepsyFlag(argv[4], params.epilepsy)) return false;
    if (!parseIntInRange(argv[5], 1, 1000, params.explosionProbability)) return false;
    if (!parseIntInRange(argv[6], 1, 10, params.minExplosionRadius)) return false;
    if (!parseIntInRange(argv[7], 1, 10, params.maxExplosionRadius)) return false;
    if (params.maxExplosionRadius < params.minExplosionRadius) return false;
    return true;
}

static void printHelp(const char* programName) {
    std::cout <<
        "Matrix - лабораторная работа по ООП\n\n"
        "Использование:\n"
        "  " << programName << "                                                    диалоговый режим\n"
        "  " << programName << " <частота> <скорость> <длина> <Y|N> <вероятность> <мин> <макс>\n"
        "  " << programName << " --help | /?                                          справка\n\n"
        "Параметры:\n"
        "  частота      1..30   - появление линий (линий/сек)\n"
        "  скорость     1..30   - скорость линии (симв/сек)\n"
        "  длина        1..30   - длина линии (символов)\n"
        "  Y|N                   - режим эпилепсии\n"
        "  вероятность 1..1000  - вероятность взрыва на каждом шаге линии\n"
        "  мин радиус   1..10   - минимальный радиус взрыва\n"
        "  макс радиус  1..10   - максимальный радиус взрыва\n\n"
        "Пример:\n"
        "  " << programName << " 3 23 8 Y 100 1 3\n";
}

int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "/?")) {
        printHelp(argv[0]);
        return 0;
    }

    Params params;
    if (argc == 1) {
        params = readParamsInteractively();
    } else if (!readParamsFromCli(argc, argv, params)) {
        std::cerr << "Ошибка: некорректные аргументы командной строки.\n\n";
        printHelp(argv[0]);
        return 1;
    }

    AppManager app(params);
    app.run();
    return 0;
}
