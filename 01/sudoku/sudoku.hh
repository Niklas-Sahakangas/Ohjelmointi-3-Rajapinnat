#ifndef SUDOKU_HH
#define SUDOKU_HH

#include <vector>

using namespace std;

// Sizes of a block and the whole sudoku
const unsigned int BLOCK_SIZE = 3;
const unsigned int SIZE = 3 * BLOCK_SIZE;

class Sudoku
{
public:
    Sudoku();

    void print();


    /*Jäsenfunktio set(int i, int j, char c):
    asettaa Sudoku-ruudukon rivin i sarakkeen j ruutuun merkin c.
    param:int i, int j, char c*/
    void set(int i, int j, char c);


    /*tutkii, onko Sudoku-ruudukon nykyinen sisältö laillinen.
     * Funktio palauttaa arvon true, jos on, ja muuten arvon false.*/
    bool check();


private:
    vector<vector<char>> grid_; // Pelikartta
    int height_;

};

#endif // SUDOKU_HH
