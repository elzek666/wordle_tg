#include "Game.h"
#include "Dictionary.h"
#include <iostream>
#include <stdexcept>

int main(){
    try {
        std::string guess;
        Dictionary dictionary("data/words.txt");
        Game game(dictionary.getRandomWord());

        while (game.getStatus() == Status::InProgress) {
            std::cout << "Attempts remaining: " << game.getRemainingAttempts() << '\n';
            std::cout << "Enter your guess: ";
            if(!std::getline(std::cin, guess)) return 0;
            if(!game.isValidWord(guess)){
                std::cout << "Invalid word. Try again.\n";
                continue;
            }
            if(!dictionary.contains(guess)){
                std::cout << "Word not found!\n";
                continue;
            }

            const auto result = game.evaluateGuess(guess);
            game.submitGuess(guess);

            for(const auto state : result){
                switch(state){
                    case LetterState::Correct:
                    std::cout << "🟩";
                    break;
                    
                    case LetterState::Misplaced:
                    std::cout << "🟨";
                    break;
                    
                    case LetterState::Absent:
                    std::cout << "⬛";
                    break;
                }
            }
            std::cout << '\n';
        }

        if(game.getStatus() == Status::Win){
            std::cout << "Congratulations! You won!\n"
                    << "Attempts used: " << game.getPreviousWords().size() << '\n';
        } else {
            std::cout << "You lose!\n";
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}