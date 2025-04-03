#ifndef MOSTVOWELS_HH
#define MOSTVOWELS_HH
#include "basegame.hh"

class MostVowels: public BaseGame
{
public:
    //Constructor
    MostVowels(unsigned int rounds);

    //Destructor
    virtual ~MostVowels();

    void printGameName() const;

    unsigned int roundWinner(const std::string& word1,
                             const std::string& word2) const;

private:
    unsigned int rounds_;
};

#endif // MOSTVOWELS_HH
