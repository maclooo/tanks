#include <httplib.h>
#include <iostream>
#include <string>

#include "dictionary.h"

#ifndef PUBLIC_DIR
#  define PUBLIC_DIR "public"
#endif
#ifndef DATA_DIR
#  define DATA_DIR "data"
#endif

int main() {
    // --- Загрузка словаря ---
    Dictionary dict;
    const std::string wordsPath = std::string(DATA_DIR) + "/words.txt";

    if (!dict.loadFromFile(wordsPath)) {
        std::cerr << "Failed to load dictionary. Exiting.\n";
        return 1;
    }

    // --- Выбираем случайное слово при старте ---
    const std::string secret = dict.getRandomWord();
    //std::cout << "[Game] Secret word: " << secret << "\n"; // строка для провекрки слова(при каждом запуске должно быть разное слово)
    std::cout << "[Game] Secret word chosen (length=" << secret.size() << ")\n";

    // --- HTTP сервер ---
    httplib::Server svr;

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(
            "<!doctype html><html><body>"
            "<h1>Hello, Wordle!</h1>"
            "<p>C++ HTTP server is running.</p>"
            "</body></html>",
            "text/html");
        });

    svr.set_mount_point("/static", PUBLIC_DIR);

    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("pong", "text/plain");
        });

    // Тестовый эндпоинт: проверить слово через isValidWord
    svr.Get("/check", [&dict](const httplib::Request& req, httplib::Response& res) {
        auto it = req.params.find("word");
        if (it == req.params.end()) {
            res.status = 400;
            res.set_content("Missing 'word' parameter", "text/plain");
            return;
        }
        const std::string& word = it->second;
        const bool valid = dict.isValidWord(word);
        res.set_content(valid ? "valid" : "invalid", "text/plain");
        });

    std::cout << "Server listening on http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}