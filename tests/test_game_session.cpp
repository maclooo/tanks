#include "game_session.h"

#include <gtest/gtest.h>
#include <memory>
#include <sstream>

class GameSessionTests : public ::testing::Test {
protected:
    void SetUp() override {
        std::istringstream words("apple\n");
        ASSERT_TRUE(dictionary.loadFromStream(words));
        session = std::make_unique<GameSession>(dictionary);
    }

    Dictionary dictionary;
    std::unique_ptr<GameSession> session;
    const std::array<LetterStatus, 5> wrong{
        LetterStatus::RED, LetterStatus::RED, LetterStatus::RED,
        LetterStatus::RED, LetterStatus::RED
    };
    const std::array<LetterStatus, 5> correct{
        LetterStatus::GREEN, LetterStatus::GREEN, LetterStatus::GREEN,
        LetterStatus::GREEN, LetterStatus::GREEN
    };
};

TEST_F(GameSessionTests, StartsWithEmptyHistory) {
    EXPECT_TRUE(session->getAttempts().empty());
    EXPECT_EQ(session->getStatus(), GameStatus::IN_PROGRESS);
    EXPECT_EQ(session->getAttemptsLeft(), 5);
}

TEST_F(GameSessionTests, WinningAttemptEndsGame) {
    ASSERT_TRUE(session->addAttempt("apple", correct));

    EXPECT_EQ(session->getStatus(), GameStatus::WIN);
    EXPECT_EQ(session->getAttempts().size(), 1);
    EXPECT_EQ(session->getAttemptsLeft(), 4);
}

TEST_F(GameSessionTests, FifthIncorrectAttemptLosesGame) {
    for (int i = 0; i < 5; ++i) {
        ASSERT_TRUE(session->addAttempt("other", wrong));
    }

    EXPECT_EQ(session->getStatus(), GameStatus::LOSE);
    EXPECT_EQ(session->getAttempts().size(), 5);
    EXPECT_EQ(session->getAttemptsLeft(), 0);
}

TEST_F(GameSessionTests, RejectsAttemptAfterWin) {
    ASSERT_TRUE(session->addAttempt("apple", correct));

    EXPECT_FALSE(session->addAttempt("other", wrong));
    EXPECT_EQ(session->getAttempts().size(), 1);
}

TEST_F(GameSessionTests, RejectsAttemptAfterLoss) {
    for (int i = 0; i < 5; ++i) {
        ASSERT_TRUE(session->addAttempt("other", wrong));
    }

    EXPECT_FALSE(session->addAttempt("other", wrong));
    EXPECT_EQ(session->getAttempts().size(), 5);
}

TEST_F(GameSessionTests, ResetStartsNewGame) {
    ASSERT_TRUE(session->addAttempt("other", wrong));

    session->resetGame();

    EXPECT_TRUE(session->getAttempts().empty());
    EXPECT_EQ(session->getStatus(), GameStatus::IN_PROGRESS);
    EXPECT_EQ(session->getAttemptsLeft(), 5);
    EXPECT_EQ(session->getSecretWord(), "apple");
}
