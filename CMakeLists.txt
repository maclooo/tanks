cmake_minimum_required(VERSION 3.16)
project(Wordle LANGUAGES CXX)

# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Предупреждения
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

# --- cpp-httplib (header-only) через FetchContent ---
include(FetchContent)
FetchContent_Declare(
    cpp_httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG        v0.18.3
)
set(HTTPLIB_REQUIRE_OPENSSL OFF CACHE BOOL "" FORCE)
set(HTTPLIB_REQUIRE_ZLIB    OFF CACHE BOOL "" FORCE)
set(HTTPLIB_COMPILE         OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(cpp_httplib)

# --- Основной исполняемый файл ---
add_executable(server
    src/main.cpp
    src/dictionary.cpp # <-- ДОБАВИЛИ реализацию Dictionary
    src/word_checker.cpp 
 "src/word_checker.cpp" "include/word_checker.h")
target_include_directories(server PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(server PRIVATE httplib::httplib)

# На Windows нужен Winsock
if (WIN32)
    target_link_libraries(server PRIVATE ws2_32)
endif()

# Пути к папкам public/ и data/
file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}/public" PUBLIC_DIR_PATH)
file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}/data"   DATA_DIR_PATH)

target_compile_definitions(server PRIVATE
    PUBLIC_DIR="${PUBLIC_DIR_PATH}"
    DATA_DIR="${DATA_DIR_PATH}"    # <-- ДОБАВИЛИ макрос для data/
)

# --- Тесты ---
enable_testing()
add_subdirectory(tests)