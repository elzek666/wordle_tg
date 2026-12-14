#include "Game.h"
#include <algorithm>
#include <cctype>
#include <string>

Game::Game(const std::string& word)
    :m_word(normalizeWord(word))
{
    if(!isValidWord(word)) throw std::invalid_argument("Invalid word");
}

void Game::submitGuess(const std::string& word){
    if(m_status != Status::InProgress || !isValidWord(word)) return;

    const std::string normalizedWord = normalizeWord(word);

    m_previousWords.push_back(normalizedWord);
    if(normalizedWord == m_word){
        m_status = Status::Win;
        return;
    }
    
    if(getRemainingAttempts() == 0){
        m_status = Status::Lose;
    }
}

bool Game::isValidWord(const std::string& word) const{
    if(word.size() != WORD_LENGTH){
        return false;
    }

    for(char x : word){
        const bool isUpper = (x >= 'A' && x <= 'Z');
        const bool isLower = (x >= 'a' && x <= 'z');
        if(!isUpper && !isLower){
            return false;
        }
    }
    
    return true;
}

int Game::getRemainingAttempts() const{
    return MAX_ATTEMPTS - static_cast<int>(m_previousWords.size());
}

Status Game::getStatus() const{
    return m_status;
}

const std::vector<std::string>& Game::getPreviousWords() const{
    return m_previousWords;
}

std::string Game::normalizeWord(const std::string& word){
    std::string result = word;
    std::transform(result.begin(), result.end(), result.begin(),
    [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return result;
}

std::array<LetterState, Game::WORD_LENGTH> Game::evaluateGuess(const std::string& word) const{
    if(!isValidWord(word)) throw std::invalid_argument("Invalid word");

    const std::string normalizedWord = normalizeWord(word);
    std::array<LetterState, WORD_LENGTH> result;
    result.fill(LetterState::Absent);

    std::array<int, ALPHABET_SIZE> remainingLetters{};

    for(std::size_t i = 0; i < WORD_LENGTH; i++){
        if(normalizedWord[i] == m_word[i]){
            result[i] = LetterState::Correct;
        } else {
            remainingLetters[m_word[i] - 'A']++;
        }
    }

    for(std::size_t i = 0; i < WORD_LENGTH; i++){
        if(result[i] == LetterState::Correct) continue;
        const int index = normalizedWord[i] - 'A';
        if(remainingLetters[index] > 0){
            result[i] = LetterState::Misplaced;
            remainingLetters[index]--;
        }
    }

    return result;
}