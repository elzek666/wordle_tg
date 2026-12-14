#include "WordUtils.h"

#include <algorithm>
#include <cctype>

std::string WordUtils::normalizeWord(const std::string& word){
    std::string result = word;
    std::transform(result.begin(), result.end(), result.begin(),
    [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return result;
}