#pragma once

#include <cstddef>
#include <string>
#include <vector>
#include <filesystem>

class Dictionary{
    public:
        explicit Dictionary(const std::filesystem::path& path);
        [[nodiscard]] bool contains(const std::string& word) const;
        [[nodiscard]] std::string getRandomWord() const;
        [[nodiscard]] std::size_t size() const;
    private:
        std::vector<std::string> m_words;
        void loadWords(const std::filesystem::path& path);
};