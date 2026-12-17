#include "word_checker.h"

#include <cassert>
#include <cstddef>

const char* letterStatusToString(LetterStatus s) {
    switch (s) {
    case LetterStatus::GREEN:  return "GREEN";
    case LetterStatus::YELLOW: return "YELLOW";
    case LetterStatus::RED:    return "RED";
    }
    return "UNKNOWN";
}

std::array<LetterStatus, 5> checkGuess(const std::string& guess,
    const std::string& target) {
    // Предусловия: оба слова по 5 букв
    assert(guess.size() == 5 && target.size() == 5);

    std::array<LetterStatus, 5> result{};
    // Сколько раз каждая буква из target ещё "свободна" для YELLOW
    std::array<int, 26> remaining{};  // 0 для всех

    // --- Проход 1: ищем точные совпадения (GREEN) ---
    for (std::size_t i = 0; i < 5; ++i) {
        if (guess[i] == target[i]) {
            result[i] = LetterStatus::GREEN;
        }
        else {
            result[i] = LetterStatus::RED;  // по умолчанию
            // Буква target[i] ещё может дать YELLOW другой букве guess
            remaining[target[i] - 'a']++;
        }
    }

    // --- Проход 2: ищем буквы не на своём месте (YELLOW) ---
    for (std::size_t i = 0; i < 5; ++i) {
        if (result[i] == LetterStatus::GREEN) continue;  // уже обработано

        const int idx = guess[i] - 'a';
        if (remaining[idx] > 0) {
            result[i] = LetterStatus::YELLOW;
            remaining[idx]--;  // "потратили" одно вхождение
        }
        // иначе остаётся RED
    }

    return result;
}