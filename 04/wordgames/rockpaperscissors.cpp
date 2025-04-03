#include "rockpaperscissors.hh"
#include "iostream"

RockPaperScissors::RockPaperScissors(unsigned int rounds): BaseGame(rounds)
{

}

RockPaperScissors::~RockPaperScissors()
{

}

void RockPaperScissors::printGameName() const{
    std::cout << "Rock-Paper-Scissors Game" << std::endl;
}



unsigned int RockPaperScissors::roundWinner(const std::string &word1, const std::string &word2) const{
    // First validate inputs
    const std::string valid[] = {"rock", "paper", "scissors"};
    bool valid1 = (word1 == valid[0] || word1 == valid[1] || word1 == valid[2]);
    bool valid2 = (word2 == valid[0] || word2 == valid[1] || word2 == valid[2]);

    if (!valid1 and !valid2) {
        return 0;
    }
    if (!valid1) {
        return 2;
    }
    if (!valid2) {
        return 1;
    }

    if (word1 == word2) {
        return 0; // It's a tie
    }

    if ((word1 == "rock" && word2 == "scissors") ||
        (word1 == "scissors" && word2 == "paper") ||
        (word1 == "paper" && word2 == "rock")) {
        return 1; // word1 wins
    }

    return 2; // word2 wins
}
