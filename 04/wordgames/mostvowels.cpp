#include "mostvowels.hh"
#include <iostream>
#include "vector"
#include <string>
#include <algorithm>

MostVowels::MostVowels(unsigned int rounds): BaseGame(rounds)
{

}

MostVowels::~MostVowels()
{

}

void MostVowels::printGameName() const
{
    std::cout << "Most Vowels Game" << std::endl;
}

unsigned int MostVowels::roundWinner(const std::string &word1, const std::string &word2) const
{
    std::vector<char>Vowels = {'A', 'a', 'E','e', 'I','i',
                               'O', 'o', 'U', 'u', 'Y', 'y'};

    int word1_counter = 0;
    int word2_counter = 0;

    for (char x : word1) {
        if (std::find(Vowels.begin(), Vowels.end(), x) != Vowels.end()) {
            word1_counter += 1;
        }
    }

    for (char x : word2) {
        if (std::find(Vowels.begin(), Vowels.end(), x) != Vowels.end()) {
            word2_counter += 1;
        }
    }

    if(word1_counter > word2_counter)
    {
        return 1;
    }
    else if(word1_counter < word2_counter)
    {
        return 2;
    }
    else
    {
        return 0;
    }
}
