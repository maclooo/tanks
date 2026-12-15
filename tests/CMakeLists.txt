# Тесты для word_checker
add_executable(test_word_checker test_word_checker.cpp)
target_include_directories(test_word_checker PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_sources(test_word_checker PRIVATE ${CMAKE_SOURCE_DIR}/src/word_checker.cpp)

add_test(NAME word_checker_tests COMMAND test_word_checker)