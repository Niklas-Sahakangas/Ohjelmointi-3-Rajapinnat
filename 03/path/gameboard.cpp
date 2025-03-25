#include "gameboard.hh"
#include "iostream"

using namespace std;

GameBoard::GameBoard():board_(ROWS, vector<shared_ptr<char>>(COLUMNS, nullptr))
{
    // Alustetaan pelilauta siten, että jokaista mahdollista paikkaa esitetään merkillä o.

    for (unsigned int row = 0; row < ROWS; ++ row){

        for (unsigned int col = 0; col < COLUMNS; ++col){

            if (row == 0 or row == 4 or col == 1 or (row ==2 and col == 2)){
                board_[row][col] = nullptr;
            }
            else{
                board_[row][col] = make_shared<char>(' ');
            }
        }
    }
}

GameBoard::~GameBoard()
{

}

void GameBoard::initialFill() {

    for (int i = 0; i < 4; ++i) {
        board_[0][i] = make_unique<char>('G');
        board_[4][i] = make_unique<char>('R');
    }
}

void GameBoard::print() const
{
    cout << "===============" << endl;
    cout << "|   | 1 2 3 4 |" << endl;
    cout << "---------------" << endl;

    for(unsigned int row = 0; row < ROWS; ++row){
        cout <<"| "<< row+1 <<" | ";
        for (unsigned int column = 0; column < COLUMNS; ++column){

            if (board_.at(row).at(column) == nullptr) {
                cout << "o ";
            } else if (board_.at(row).at(column)) {
                cout << *board_.at(row).at(column) << " ";
            } else {
                cout << "  ";
            }
        }
        cout << "|" << endl;
    }
    cout << "===============" << endl;
}

bool GameBoard::isGameOver() const
{

}

bool GameBoard::isValidLocations(const Location &start, const Location &destination) const
{

}

bool GameBoard::move(const Location &start, const Location &destination)
{
    return true;
}
