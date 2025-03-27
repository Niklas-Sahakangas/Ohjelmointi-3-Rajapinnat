#include "gameboard.hh"
#include "iostream"
#include "algorithm"
using namespace std;

GameBoard::GameBoard():board_(ROWS, vector<shared_ptr<char>>(COLUMNS, nullptr))
{
    // Alustetaan pelilauta siten, että jokaista mahdollista paikkaa esitetään merkillä o.

    for (unsigned int row = 0; row < ROWS; ++ row){

        for (unsigned int col = 0; col < COLUMNS; ++col){

            // Tarkastetaan, että piste on halutulla pelilaudalla
            if (row == 0 or row == 4 or col == 1 or (row ==2 and col == 2)){
                board_[row][col] = nullptr;
            }
            else{
                board_[row][col] = make_unique<char>(' ');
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
            } else{
                cout << *board_.at(row).at(column) << " ";
            }
        }
        cout << "|" << endl;
    }
    cout << "===============" << endl;
}


bool GameBoard::isGameOver() const
{
    // Jos ensimmäinen rivi ei ole punainen ja viimeinen vihreä,
    // peli ei ole loppunut.

    for (unsigned int i = 0; i < COLUMNS; ++i){

        if (!board_[0][i] or !board_[4][i]) {
            return false;
        }

        if (*board_[0][i] != 'R' or *board_[4][i] != 'G') {
            return false;
        }
    }
    return true;
}


bool GameBoard::isValidLocations(const Location &start, const Location &destination) const
{
    // Tarkastetaan, että piste pelialueella
    if(start.y >= ROWS or destination.y >= ROWS or
       start.x >= COLUMNS or destination.x >= COLUMNS){
        return false;
    }

    // Lähtöpisteessä pitää olla pelinappula ja toinen piste tyhjä
    if (!board_.at(start.y).at(start.x) or
        (*board_.at(start.y).at(start.x) != 'G' && *board_.at(start.y).at(start.x) != 'R') or
        (board_.at(destination.y).at(destination.x) != nullptr)) {
        return false;
    }

    return true;
}


bool GameBoard::move(const Location &start, const Location &destination)
{
    if (!isValidLocations(start, destination) or
        !is_path_available(start, destination)){
        return false;
    }

    auto& previous = board_.at(start.y).at(start.x);

    board_.at(destination.y).at(destination.x) = std::move(previous);

    return true;
}


bool GameBoard::is_path_available(const Location &start, const Location &destination) const
{
    vector<pair<int,int>> possible_directions = {{1,0}, {-1,0}, {0,1}, {0,-1}};

    auto current_position = start;
    vector<pair<int,int>> already_visited = {{start.x, start.y}};
    int steps_taken = 0; // Tähän tallennetaan kuljetut askeleet

    while(steps_taken <= 9) {

        bool moved = false; // Tähän tallennetaan liikkuiko pelinappula

        if (steps_taken == 9){
            return true;
        }

        for (auto direction : possible_directions) {

            int new_x = current_position.x + direction.first;
            int new_y = current_position.y + direction.second;

            pair<int,int> new_position = {new_x, new_y};

            // Tarkistetaan, että uudet koordinaatit ovat laudan sisällä
            if (new_x < 0 or new_x >= 4 or new_y < 0 or new_y >= 5) {
                continue;
            }

            // Tarkistetaan, että seuraava paikka on tyhjä
            if (board_.at(new_y).at(new_x) == nullptr) {

                auto it = find(already_visited.begin(), already_visited.end(), new_position);
                if (it != already_visited.end()) {
                    already_visited.erase(it); // Sallitaan uudelleenkäynti seuraavalla kierroksella
                }

                already_visited.push_back(new_position);

                current_position.x = new_x;
                current_position.y = new_y;

                moved = true;
                ++steps_taken;

                // Jos saavuttiin kohteeseen, palautetaan true
                if (current_position.x == destination.x && current_position.y == destination.y) {
                    return true;
                }
                break;
            }
        }
        if (!moved) {
            return false;
        }
    }
    return false;
}
