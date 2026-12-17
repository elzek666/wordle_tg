cmake_minimum_required(VERSION 3.20)

project(Wordle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(GameLogic
    src/Game.cpp
    src/Dictionary.cpp
    src/WordUtils.cpp
)

target_include_directories(GameLogic PUBLIC include)

add_executable(Wordle src/main.cpp)
target_link_libraries(Wordle PRIVATE GameLogic)

add_executable(WordleTests tests/GameTests.cpp)
target_link_libraries(WordleTests PRIVATE GameLogic)

enable_testing()
add_test(NAME GameTests COMMAND WordleTests)

add_executable(DictionaryTests tests/DictionaryTests.cpp)

target_link_libraries(DictionaryTests PRIVATE GameLogic)

add_test(NAME DictionaryTests COMMAND DictionaryTests)

set_tests_properties(DictionaryTests PROPERTIES
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)