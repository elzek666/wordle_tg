    #include "Dictionary.h"

    #include <cassert>
    #include <iostream>
    #include <string>
    #include <stdexcept>

    void testDictionarySize()
    {
        Dictionary dictionary("tests/data/test_words.txt");
        const auto size = dictionary.size();
        assert(size == 5);
    }

    void testContainsExistingWord()
    {   
        Dictionary dictionary("tests/data/test_words.txt");
        const bool found = dictionary.contains("APPLE");
        assert(found);
    }

    void testContainsMissingWord()
    {
        Dictionary dictionary("tests/data/test_words.txt");
        const bool found = dictionary.contains("BRAIN");
        assert(!found);
    }

    void testCaseInsensitiveSearch()
    {
        Dictionary dictionary("tests/data/test_words.txt");
        const bool found1 = dictionary.contains("HOUSE");
        const bool found2 = dictionary.contains("house");
        const bool found3 = dictionary.contains("HoUsE");
        assert(found1);
        assert(found2);
        assert(found3);
    }

    void testRandomWord()
    {
        Dictionary dictionary("tests/data/test_words.txt");
        const std::string rdWord = dictionary.getRandomWord();
        assert(dictionary.contains(rdWord));
    }

    void testMissingFile()
    {
        bool exceptionThrown = false;

        try {
            Dictionary dictionary("tests/data/missing.txt");
        } catch (const std::runtime_error& e) {
            exceptionThrown = true;
            assert(std::string(e.what()) == "Cannot open dictionary file");
        }

        assert(exceptionThrown);
    }

    void testEmptyFile()
    {
        bool exceptionThrown = false;

        try {
            Dictionary dictionary("tests/data/empty.txt");
        } catch (const std::runtime_error& e) {
            exceptionThrown = true;
            assert(std::string(e.what()) == "No words in file");
        }

        assert(exceptionThrown);
    }

    void testEmptyLines()
    {
        Dictionary dictionary("tests/data/test_words.txt");

        const bool containsEmpty = dictionary.contains("");
        const bool containsTrain = dictionary.contains("TRAIN");
        const auto third = dictionary.size();

        assert(!containsEmpty);
        assert(containsTrain);
        assert(third == 5);
    }

    int main()
    {
        testDictionarySize();
        testContainsExistingWord();
        testContainsMissingWord();
        testCaseInsensitiveSearch();
        testRandomWord();
        testMissingFile();
        testEmptyFile();
        testEmptyLines();

        std::cout << "All dictionary tests passed!\n";

        return 0;
    }