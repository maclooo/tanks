#pragma once

#include "dictionary.h"
#include "word_checker.h"

#include <array>
#include <string>
#include <vector>

enum class GameStatus {
    IN_PROGRESS,
    WIN,
    LOSE
};

struct Attempt {
    std::string word;
    std::array<LetterStatus, 5> statuses;
};

class GameSession {
public:
    explicit GameSession(Dictionary& dictionary);

    bool addAttempt(const std::string& word,
        const std::array<LetterStatus, 5>& statuses);
    void resetGame();

    const std::string& getSecretWord() const;
    const std::vector<Attempt>& getAttempts() const;
    GameStatus getStatus() const;
    std::size_t getAttemptsLeft() const;

private:
    static constexpr std::size_t MAX_ATTEMPTS = 5;

    Dictionary& dictionary_;
    std::string secretWord_;
    std::vector<Attempt> attempts_;
    GameStatus status_ = GameStatus::IN_PROGRESS;
};
