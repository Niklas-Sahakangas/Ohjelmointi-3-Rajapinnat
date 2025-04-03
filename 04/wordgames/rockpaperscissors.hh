#ifndef ROCKPAPERSCISSORS_HH
#define ROCKPAPERSCISSORS_HH
#include "basegame.hh"


class RockPaperScissors: public BaseGame
{
public:
    //Constructor
    RockPaperScissors(unsigned int rounds);

    //Destructor
    virtual ~RockPaperScissors();

    void printGameName() const;

    unsigned int roundWinner(const std::string& word1,
                             const std::string& word2) const;
private:

};

#endif // ROCKPAPERSCISSORS_HH
