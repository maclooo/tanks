#pragma once

#include <string>
#include <array>

// Статус каждой буквы в догадке
enum class LetterStatus {
    RED,    // буквы нет в загаданном слове (или все вхождения уже учтены)
    YELLOW, // буква есть, но не на этой позиции
    GREEN   // буква совпала точно
};

// Преобразовать статус в строку (для JSON-ответа)
const char* letterStatusToString(LetterStatus s);

// Проверить догадку guess против загаданного слова target.
// Оба слова должны быть длиной 5 букв (lowercase).
// Возвращает массив из 5 статусов.
std::array<LetterStatus, 5> checkGuess(const std::string& guess,
    const std::string& target);