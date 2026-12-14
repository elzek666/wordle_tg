#include "Game.h"
#include <cassert>
#include <iostream>

void testInitialState()
{
    Game game("APPLE");

    assert(game.getRemainingAttempts() == 6);
    assert(game.getStatus() == Status::InProgress);
    assert(game.getPreviousWords().empty());
}

void testInvalidWordLength()
{
    Game game("APPLE");

    game.submitGuess("CAT");

    assert(game.getRemainingAttempts() == 6);
    assert(game.getPreviousWords().empty());
    assert(game.getStatus() == Status::InProgress);
}

void testInvalidCharacters()
{
    Game game("APPLE");

    game.submitGuess("AB1DE");
    game.submitGuess("AB@DE");
    game.submitGuess("AB DE");
    game.submitGuess("12345");
    game.submitGuess("ABCDE!");

    assert(game.getRemainingAttempts() == 6);
    assert(game.getPreviousWords().empty());
    assert(game.getStatus() == Status::InProgress);
}

void testValidIncorrectWord()
{
    Game game("APPLE");

    game.submitGuess("HOUSE");

    assert(game.getRemainingAttempts() == 5);
    assert(game.getStatus() == Status::InProgress);
    assert(game.getPreviousWords().size() == 1);
    assert(game.getPreviousWords().at(0) == "HOUSE");
}

void testWinFirstAttempt()
{
    Game game("APPLE");

    game.submitGuess("APPLE");

    assert(game.getStatus() == Status::Win);
    assert(game.getRemainingAttempts() == 5);
    assert(game.getPreviousWords().size() == 1);
    assert(game.getPreviousWords().at(0) == "APPLE");
}

void testLoseAfterSixAttempts()
{
    Game game("APPLE");

    game.submitGuess("HOUSE");
    game.submitGuess("TRAIN");
    game.submitGuess("GRAPE");
    game.submitGuess("CRANE");
    game.submitGuess("LIGHT");

    assert(game.getStatus() == Status::InProgress);
    assert(game.getRemainingAttempts() == 1);

    game.submitGuess("WATER");

    assert(game.getStatus() == Status::Lose);
    assert(game.getRemainingAttempts() == 0);
    assert(game.getPreviousWords().size() == 6);
}

void testWinLastAttempt()
{
    Game game("APPLE");

    game.submitGuess("HOUSE");
    game.submitGuess("TRAIN");
    game.submitGuess("GRAPE");
    game.submitGuess("CRANE");
    game.submitGuess("LIGHT");

    assert(game.getStatus() == Status::InProgress);
    assert(game.getRemainingAttempts() == 1);

    game.submitGuess("APPLE");

    assert(game.getStatus() == Status::Win);
    assert(game.getRemainingAttempts() == 0);
    assert(game.getPreviousWords().size() == 6);
}

void testSubmitAfterWin()
{
    Game game("APPLE");

    game.submitGuess("APPLE");

    assert(game.getStatus() == Status::Win);

    game.submitGuess("HOUSE");

    assert(game.getStatus() == Status::Win);
    assert(game.getRemainingAttempts() == 5);
    assert(game.getPreviousWords().size() == 1);
    assert(game.getPreviousWords().at(0) == "APPLE");
}

void testSubmitAfterLose()
{
    Game game("APPLE");

    game.submitGuess("HOUSE");
    game.submitGuess("TRAIN");
    game.submitGuess("GRAPE");
    game.submitGuess("CRANE");
    game.submitGuess("LIGHT");
    game.submitGuess("WATER");

    assert(game.getStatus() == Status::Lose);

    game.submitGuess("APPLE");

    assert(game.getStatus() == Status::Lose);
    assert(game.getRemainingAttempts() == 0);
    assert(game.getPreviousWords().size() == 6);
    assert(game.getPreviousWords().back() == "WATER");
}

void testPreviousWordsHistory()
{
    Game game("APPLE");

    game.submitGuess("HOUSE");
    game.submitGuess("CAT");
    game.submitGuess("TRAIN");
    game.submitGuess("12345");
    game.submitGuess("GRAPE");
    game.submitGuess("APPLE");

    const std::vector<std::string>& history = game.getPreviousWords();

    assert(history.size() == 4);
    assert(history.at(0) == "HOUSE");
    assert(history.at(1) == "TRAIN");
    assert(history.at(2) == "GRAPE");
    assert(history.at(3) == "APPLE");

    assert(game.getRemainingAttempts() == 2);
    assert(game.getStatus() == Status::Win);
}

void testCaseInsensitive()
{
    Game game("aPpLe");

    game.submitGuess("hOuSe");
    game.submitGuess("apple");

    assert(game.getStatus() == Status::Win);
    assert(game.getPreviousWords().at(0) == "HOUSE");
    assert(game.getPreviousWords().at(1) == "APPLE");
}

int main()
{
    testInitialState();
    testInvalidWordLength();
    testInvalidCharacters();
    testValidIncorrectWord();
    testWinFirstAttempt();
    testLoseAfterSixAttempts();
    testWinLastAttempt();
    testSubmitAfterWin();
    testSubmitAfterLose();
    testPreviousWordsHistory();
    testCaseInsensitive();

    std::cout << "All tests passed!\n";

    return 0;
}