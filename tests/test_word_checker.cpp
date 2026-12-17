#include "word_checker.h"

#include <iostream>
#include <cassert>
#include <array>

using Result = std::array<LetterStatus, 5>;

static void expect(const Result& got, const Result& expected, const char* msg) {
    bool ok = (got == expected);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << msg << "\n";
    if (!ok) {
        std::cout << "  got:      ";
        for (auto s : got) std::cout << letterStatusToString(s) << " ";
        std::cout << "\n  expected: ";
        for (auto s : expected) std::cout << letterStatusToString(s) << " ";
        std::cout << "\n";
    }
}

int main() {
    // 1. Полное совпадение
    expect(checkGuess("apple", "apple"),
        { LetterStatus::GREEN, LetterStatus::GREEN, LetterStatus::GREEN,
         LetterStatus::GREEN, LetterStatus::GREEN },
        "полное совпадение");

    // 2. Полное несовпадение
    expect(checkGuess("abcde", "fghij"),
        { LetterStatus::RED, LetterStatus::RED, LetterStatus::RED,
         LetterStatus::RED, LetterStatus::RED },
        "полное несовпадение");

    // 3. Все буквы есть, но не на своих местах
    expect(checkGuess("elppa", "apple"),
        { LetterStatus::YELLOW, LetterStatus::YELLOW, LetterStatus::YELLOW,
         LetterStatus::YELLOW, LetterStatus::YELLOW },
        "все буквы переставлены");

    // 4. Пример из ТЗ: target="ramka", guess="ataka"
    expect(checkGuess("ataka", "ramka"),
        { LetterStatus::YELLOW, LetterStatus::RED, LetterStatus::RED,
         LetterStatus::GREEN, LetterStatus::GREEN },
        "пример из ТЗ (дублирующиеся буквы)");

    // 5. Дубликаты в guess, которых нет в target
    expect(checkGuess("aaaab", "ccdde"),
        { LetterStatus::RED, LetterStatus::RED, LetterStatus::RED,
         LetterStatus::RED, LetterStatus::RED },
        "дубликаты в guess, которых нет в target");

    // 6. Одна буква в guess совпадает дважды, но в target только одна
    expect(checkGuess("aabbb", "acdef"),
        { LetterStatus::GREEN, LetterStatus::RED, LetterStatus::RED,
         LetterStatus::RED, LetterStatus::RED },
        "лишний дубликат в guess");

    std::cout << "\nAll tests completed.\n";
    return 0;
}