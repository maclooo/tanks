#include <httplib.h>
#include <iostream>
#include <string>

#ifndef PUBLIC_DIR
#  define PUBLIC_DIR "public"
#endif

int main() {
    httplib::Server svr;

    // Корневая страница
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(
            "<!doctype html><html><body>"
            "<h1>Hello, Wordle!</h1>"
            "<p>C++ HTTP server is running.</p>"
            "</body></html>",
            "text/html");
    });

    // Статика из public/ (HTML, CSS, JS)
    svr.set_mount_point("/static", PUBLIC_DIR);

    // Тестовый endpoint
    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("pong", "text/plain");
    });

    std::cout << "Server listening on http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}