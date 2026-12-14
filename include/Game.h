#pragma once

#include <vector>
#include <array>
#include <string>

enum class Status{
    Win,
    InProgress,
    Lose
};

enum class LetterState {
    Correct,
    Misplaced,
    Absent
};

class Game{
    static constexpr int WORD_LENGTH = 5;
    static constexpr int ALPHABET_SIZE = 26;

    public:
        explicit Game(const std::string& word);
        void submitGuess(const std::string& word);
        bool isValidWord(const std::string& word) const;
        int getRemainingAttempts() const;
        Status getStatus() const;
        const std::vector<std::string>& getPreviousWords() const;
        std::array<LetterState, WORD_LENGTH> evaluateGuess(const std::string& word) const;
    private:
        [[nodiscard]] static std::string normalizeWord(const std::string& word);
        static constexpr int MAX_ATTEMPTS = 6;
        Status m_status = Status::InProgress;
        const std::string m_word;
        std::vector<std::string> m_previousWords;
};