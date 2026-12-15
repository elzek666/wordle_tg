#include "Dictionary.h"
#include "WordUtils.h"
#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <string>
#include <algorithm>
#include <random>

Dictionary::Dictionary(const std::filesystem::path& path)
{
    loadWords(path);
}

bool Dictionary::contains(const std::string& word) const{
    std::string normalizedWord = WordUtils::normalizeWord(word);
    auto find = std::find(m_words.begin(), m_words.end(), normalizedWord);
    bool found = find != m_words.end();
    return found;
}

std::string Dictionary::getRandomWord() const{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<std::size_t> dist(0, size() - 1);
    return m_words[dist(gen)];
}

std::size_t Dictionary::size() const{
    return m_words.size();
}

void Dictionary::loadWords(const std::filesystem::path& path)
{
    std::ifstream file(path);
    std::string word;

    if(!file.is_open()){
        throw std::runtime_error("Cannot open dictionary file");
    }

    while (std::getline(file, word)){
        if(word.empty()){
            continue;
        }
        std::string normalizedWord = WordUtils::normalizeWord(word);
        m_words.push_back(normalizedWord);
    }

    if(m_words.empty()){
        throw std::runtime_error("No words in file");
    }
}