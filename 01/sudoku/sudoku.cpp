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
    bool has_duplicate_columns = false;
    int duplicate_columns = 0;

    bool has_duplicate_rows = false;
    int duplicate_rows = 0;

    bool has_duplicate_blocks = false;

    // Tarkistetaan rivit ja sarakkeet
    for (unsigned int i = 0; i < SIZE; ++i)
    {
        std::set<char> row, col;
        for (unsigned int j = 0; j < SIZE; ++j)
        {
            // Tarkistetaan rivit
            if (grid_[i][j] != ' ' && !row.insert(grid_[i][j]).second){
                cout << "Row " << i << " has multiple " << grid_[i][j] << "'s!" << endl;
                has_duplicate_rows = true;
                duplicate_rows = std::max(duplicate_rows, grid_[i][j] - '0'); // Muunnetaan merkki numeroksi
            }

            // Tarkistetaan sarakkeet
            if (grid_[j][i] != ' ' && !col.insert(grid_[j][i]).second){
                cout << "Column " << i << " has multiple " << grid_[j][i] << "'s!" << endl;
                has_duplicate_columns = true;
                duplicate_columns = std::max(duplicate_columns, grid_[j][i] - '0');
            }
        }
    }

    // Tarkistetaan 3x3-lohkot
    for (unsigned int blockRow = 0; blockRow < SIZE; blockRow += BLOCK_SIZE)
    {
        for (unsigned int blockCol = 0; blockCol < SIZE; blockCol += BLOCK_SIZE)
        {
            std::set<char> block;
            for (unsigned int i = 0; i < BLOCK_SIZE; i++)
            {
                for (unsigned int j = 0; j < BLOCK_SIZE; j++)
                {
                    char c = grid_[blockRow + i][blockCol + j];
                    if (c != ' ' && !block.insert(c).second){
                        cout << "Block at (" << blockRow + i << ", " << blockCol + j << ") has multiple " << c << "'s" << endl;
                        return false; // Duplikaatti lohkossa
                    }
                }
            }
        }
    }

    return !(has_duplicate_columns || has_duplicate_rows || has_duplicate_blocks);
}
