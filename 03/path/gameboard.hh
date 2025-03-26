#ifndef GAMEBOARD_HH
#define GAMEBOARD_HH

#include "vector"
#include "memory"

using namespace std;

// Gameboard size
const unsigned int ROWS = 5;
const unsigned int COLUMNS = 4;

struct Location
{
    unsigned int x;
    unsigned int y;
    bool operator==(const Location& rhs) const
    {
        return x == rhs.x and y == rhs.y;
    }
    bool operator<(const Location& rhs) const
    {
        return (x<rhs.x) or (x==rhs.x and y < rhs.y);
    }
};


class GameBoard
{
public:
    /* Funktiossa alustetaan pelilauta siten, että jokainen paikka johon pelinappula
     * voidaan asettaa on nullptr ja kaikki muu pelilaudalla alustetaan välilyönti-
     * merkillä.
     */
    GameBoard();


    // Destructor
    virtual ~GameBoard();


    /* Funktiossa alustetaan pelilauta alkutilanteeseen, jossa vihreät ja punaiset
     * pelinappulat ovat omilla riveillään. Jokainen pelinappula alustetaan
     * unique_ptr:iksi.
     */
    void initialFill();


    /* Funktiossa tulostetaan pelilaudan tilanne halutussa muodossa.
     */
    void print() const;

    /*Funktio palauttaa true jos kaikki ensimmäisen rivin alkiot ovat punaisia
     * ja kaikki viimeisen rivin alkiot ovat vihreitä. Funktio siis palauttaa
     * tiedon onko peli päättynyt.
     */
    bool isGameOver() const;


    /* Funktio tarkastaa sopiiko syötetty piste. Syöte sopii, jos se on pelialueella
     * ja alkupisteessä on pelinappula, sekä toinen piste on tyhjä (nullptr). Jos ehdot
     * täyttyy palautetaan true.
     */
    bool isValidLocations(const Location& start,
                          const Location& destination) const;

    bool is_path_available(const Location& start,
                           const Location& destination) const;


    // If possible, move a button from the start location to the destination
    // one. A move may consists of horizontal and vertical steps.
    // Return true, if move is possible, i.e. if there is a path between
    // the given locations.
    bool move(const Location& start, const Location& destination);


private:

    vector<vector<shared_ptr<char>>> board_;
};

#endif // GAMEBOARD_HH
