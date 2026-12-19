#include <httplib.h>

#include "dictionary.h"
#include "game_session.h"
#include "word_checker.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <string>

#ifndef PUBLIC_DIR
#define PUBLIC_DIR "public"
#endif

#ifndef DATA_DIR
#define DATA_DIR "data"
#endif

namespace {

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::ostringstream content;
    content << file.rdbuf();
    return content.str();
}

std::string renderBoard(const GameSession& session) {
    std::string board = "      <div class=\"board\" role=\"grid\" aria-label=\"Пять попыток по пять букв\">\n";

    for (std::size_t row = 0; row < 5; ++row) {
        board += "        <div class=\"board-row\" role=\"row\" aria-label=\"Попытка " +
            std::to_string(row + 1) + "\">\n";

        for (std::size_t column = 0; column < 5; ++column) {
            board += "          <div class=\"cell";

            if (row < session.getAttempts().size()) {
                const auto& attempt = session.getAttempts()[row];
                const auto status = attempt.statuses[column];

                if (status == LetterStatus::RED) {
                    board += " cell-red";
                }
                else if (status == LetterStatus::YELLOW) {
                    board += " cell-yellow";
                }
                else {
                    board += " cell-green";
                }

                board += "\" role=\"gridcell\">";
                board += static_cast<char>(std::toupper(
                    static_cast<unsigned char>(attempt.word[column])));
                board += "</div>\n";
            }
            else {
                board += "\" role=\"gridcell\"></div>\n";
            }
        }

        board += "        </div>\n";
    }

    board += "      </div>";
    return board;
}

std::string renderPage(const std::string& pageTemplate,
    const GameSession& session, const std::string& message) {
    std::string page = pageTemplate;
    const std::string boardStart = "      <div class=\"board\"";
    const std::string boardEnd = "      </div>\n\n      <form";
    const auto start = page.find(boardStart);
    const auto end = page.find(boardEnd, start);

    if (start == std::string::npos || end == std::string::npos) {
        throw std::runtime_error("Game board section was not found in index.html");
    }

    page.replace(start, end + std::string("      </div>").size() - start,
        renderBoard(session));

    std::string statusMessage = message;
    if (session.getStatus() == GameStatus::WIN) {
        const auto attempts = session.getAttempts().size();
        const char* attemptsLabel = attempts == 1 ? " попытку." :
            (attempts == 5 ? " попыток." : " попытки.");
        statusMessage = "Победа! Вы угадали слово за " + std::to_string(attempts) + attemptsLabel;
    }
    else if (session.getStatus() == GameStatus::LOSE) {
        statusMessage = "Игра окончена. Загаданное слово: " + session.getSecretWord() + ".";
    }

    const std::string oldMessage =
        "<p>Здесь появятся сообщения об ошибке, победе или поражении.</p>";
    const auto messagePosition = page.find(oldMessage);
    if (messagePosition != std::string::npos) {
        page.replace(messagePosition, oldMessage.size(), "<p>" + statusMessage + "</p>");
    }

    if (session.getStatus() != GameStatus::IN_PROGRESS) {
        const std::string guessForm = "<form id=\"guess-form\" class=\"guess-form\"";
        const auto formPosition = page.find(guessForm);
        if (formPosition != std::string::npos) {
            page.replace(formPosition, guessForm.size(), guessForm + " hidden");
        }

        const std::string restartForm = "<form id=\"restart-form\"";
        const auto restartPosition = page.find(restartForm);
        if (restartPosition != std::string::npos) {
            const auto formEnd = page.find('>', restartPosition);
            const auto hiddenPosition = page.find(" hidden", restartPosition);
            if (hiddenPosition != std::string::npos && hiddenPosition < formEnd) {
                page.erase(hiddenPosition, std::string(" hidden").size());
            }
        }
    }

    return page;
}

void redirectHome(httplib::Response& response) {
    response.set_redirect("/", 303);
}

}

int main() {
    Dictionary dictionary;
    const std::string wordsPath = std::string(DATA_DIR) + "/words.txt";

    if (!dictionary.loadFromFile(wordsPath)) {
        std::cerr << "Failed to load dictionary.\n";
        return 1;
    }

    GameSession session(dictionary);
    const std::string pageTemplate = readFile(std::string(PUBLIC_DIR) + "/index.html");
    std::string message;
    std::mutex sessionMutex;

    httplib::Server server;

    server.set_mount_point("/static", PUBLIC_DIR);

    server.Get("/", [&](const httplib::Request&, httplib::Response& response) {
        std::lock_guard<std::mutex> lock(sessionMutex);
        response.set_content(renderPage(pageTemplate, session, message),
            "text/html; charset=utf-8");
    });

    server.Post("/guess", [&](const httplib::Request& request, httplib::Response& response) {
        std::lock_guard<std::mutex> lock(sessionMutex);

        if (session.getStatus() != GameStatus::IN_PROGRESS) {
            redirectHome(response);
            return;
        }

        if (!request.has_param("word")) {
            message = "Введите слово из пяти букв.";
            redirectHome(response);
            return;
        }

        std::string word = request.get_param_value("word");
        std::transform(word.begin(), word.end(), word.begin(),
            [](unsigned char character) {
                return static_cast<char>(std::tolower(character));
            });

        if (word.size() != 5 ||
            !std::all_of(word.begin(), word.end(), [](unsigned char character) {
                return character >= 'a' && character <= 'z';
            })) {
            message = "Слово должно состоять из пяти латинских букв.";
            redirectHome(response);
            return;
        }

        if (!dictionary.isValidWord(word)) {
            message = "Такого слова нет в словаре.";
            redirectHome(response);
            return;
        }

        session.addAttempt(word, checkGuess(word, session.getSecretWord()));
        message.clear();
        redirectHome(response);
    });

    server.Post("/restart", [&](const httplib::Request&, httplib::Response& response) {
        std::lock_guard<std::mutex> lock(sessionMutex);
        session.resetGame();
        message.clear();
        redirectHome(response);
    });

    server.Get("/ping", [](const httplib::Request&, httplib::Response& response) {
        response.set_content("pong", "text/plain");
    });

    server.Get("/check", [&](const httplib::Request& request, httplib::Response& response) {
        if (!request.has_param("word")) {
            response.status = 400;
            response.set_content("Missing 'word' parameter", "text/plain");
            return;
        }

        const bool valid = dictionary.isValidWord(request.get_param_value("word"));
        response.set_content(valid ? "valid" : "invalid", "text/plain");
    });

    std::cout << "Server listening on http://localhost:8080\n";
    server.listen("0.0.0.0", 8080);
    return 0;
}
