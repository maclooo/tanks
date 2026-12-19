#include "game_session.h"

#include <algorithm>

GameSession::GameSession(Dictionary& dictionary)
    : dictionary_(dictionary), secretWord_(dictionary_.getRandomWord()) {
}

bool GameSession::addAttempt(const std::string& word,
    const std::array<LetterStatus, 5>& statuses) {
    if (status_ != GameStatus::IN_PROGRESS || attempts_.size() >= MAX_ATTEMPTS) {
        return false;
    }

    attempts_.push_back({word, statuses});

    const bool won = std::all_of(statuses.begin(), statuses.end(),
        [](LetterStatus status) {
            return status == LetterStatus::GREEN;
        });

    if (won) {
        status_ = GameStatus::WIN;
    }
    else if (attempts_.size() == MAX_ATTEMPTS) {
        status_ = GameStatus::LOSE;
    }

    return true;
}

void GameSession::resetGame() {
    secretWord_ = dictionary_.getRandomWord();
    attempts_.clear();
    status_ = GameStatus::IN_PROGRESS;
}

const std::string& GameSession::getSecretWord() const {
    return secretWord_;
}

const std::vector<Attempt>& GameSession::getAttempts() const {
    return attempts_;
}

GameStatus GameSession::getStatus() const {
    return status_;
}

std::size_t GameSession::getAttemptsLeft() const {
    return MAX_ATTEMPTS - attempts_.size();
}
