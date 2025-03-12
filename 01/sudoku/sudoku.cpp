#include "sudoku.hh"
#include <iostream>
#include <cmath>
#include <string>
#include <algorithm>
#include <set>

using namespace std;

Sudoku::Sudoku(): grid_(SIZE, vector<char>(SIZE, ' '))
{

}


void Sudoku::print()
{
    // Tulostetaan yläreuna
    cout << "#####################################" << endl;

    for (unsigned int height = 0; height < SIZE; ++height)
    {
        // Tulostetaan jokaisen rivin alku
        cout << "#";

        for (unsigned int width = 0; width < SIZE; ++width)
        {
            // Tulostetaan ruudun arvo
            cout << " " << grid_[height][width] << " ";

            // Lisätään pystyviiva jokaisen lohkon jälkeen
            if ((width + 1) % BLOCK_SIZE == 0 && width != SIZE - 1)
            {
                cout << "#";
            }
            else if (width != SIZE - 1)
            {
                cout << "|";
            }
        }

        // Tulostetaan rivin loppu
        cout << "#" << endl;

        // Tulostetaan erottelurivi jokaisen lohkon jälkeen
        if ((height + 1) % BLOCK_SIZE == 0 && height != SIZE - 1)
        {
            cout << "#####################################" << std::endl;
        }
        else if (height != SIZE - 1)
        {
            cout << "#---+---+---#---+---+---#---+---+---#" << std::endl;
        }
    }

    // Tulostetaan alareuna
    cout << "#####################################" << std::endl;
}

void Sudoku::set(int i, int j, char c)
{
    vector <char> valuable_C = {' ', '1','2','3','4','5','6','7','8','9'};

    if (i < 0 or i > 8 or j < 0 or j > 8)
    {
        cout << "Trying to access illegal cell (" << i << ", " << j << ")!" << endl;
        return;
    }
    else if (find(valuable_C.begin(), valuable_C.end(), c) == valuable_C.end())
    {
        cout << "Trying to set illegal character "<< c <<" to (" << i << ", " << j << ")!" << endl;
        return;
    }
    else
    {
        grid_[i][j] = c;
        return;
    }
}




bool Sudoku::check()
{
    // **Tarkistetaan rivit**
    for (unsigned int i = 0; i < SIZE; ++i)
    {
        std::set<char> row;
        char smallest_duplicate = '9' + 1; // Asetetaan arvoa suurempi kuin suurin mahdollinen numero

        for (unsigned int j = 0; j < SIZE; ++j)
        {
            char c = grid_[i][j];
            if (c != ' ' && !row.insert(c).second) {
                smallest_duplicate = min(smallest_duplicate, c);
            }
        }

        if (smallest_duplicate <= '9') { // Jos löytyi duplikaatti
            cout << "Row " << i << " has multiple " << smallest_duplicate << "'s!" << endl;
            return false;
        }
    }

    // **Tarkistetaan sarakkeet**
    for (unsigned int j = 0; j < SIZE; ++j)
    {
        std::set<char> col;
        char smallest_duplicate = '9' + 1;

        for (unsigned int i = 0; i < SIZE; ++i)
        {
            char c = grid_[i][j];
            if (c != ' ' && !col.insert(c).second) {
                smallest_duplicate = min(smallest_duplicate, c);
            }
        }

        if (smallest_duplicate <= '9') {
            cout << "Column " << j << " has multiple " << smallest_duplicate << "'s!" << endl;
            return false;
        }
    }

    // **Tarkistetaan 3x3-lohkot**
    for (unsigned int blockRow = 0; blockRow < SIZE; blockRow += BLOCK_SIZE)
    {
        for (unsigned int blockCol = 0; blockCol < SIZE; blockCol += BLOCK_SIZE)
        {
            std::set<char> block;
            char smallest_duplicate = '9' + 1;

            for (unsigned int i = 0; i < BLOCK_SIZE; i++)
            {
                for (unsigned int j = 0; j < BLOCK_SIZE; j++)
                {
                    char c = grid_[blockRow + i][blockCol + j];
                    if (c != ' ' && !block.insert(c).second) {
                        smallest_duplicate = min(smallest_duplicate, c);
                    }
                }
            }

            if (smallest_duplicate <= '9') {
                cout << "Block at (" << blockRow << ", " << blockCol << ") has multiple " << smallest_duplicate << "'s!" << endl;
                return false;
            }
        }
    }

    return true; // Sudoku on laillinen
}
