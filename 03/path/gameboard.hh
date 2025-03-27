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


    /* Funktio tarkastaa onko reitti pisteiden välillä sallittu ja palauttaa tiedon, jos
     * ehdot toteutuvat. Funktio pitää kirjaa myös ennen kuljetuista pisteistä, jotta vältetään
     * paluu samaan ruutuun josta lähdettiin. Funktio myös palauttaa onnistuneesti, jos askelien
     * määrä saavuttaa 9 (pelilaudalla pisin matka, jonka voi kulkea esteittä on 9).
     * param: Location start, Location destination
     * return: true tai false
     */
    bool is_path_available(const Location& start,
                           const Location& destination) const;


    /* Funktio tarkastaa onko pisteet sallittuja ja onko reitti niiden
     * välillä sallittu ja siirtää pistettä, jos molemmat ehdot toteutuvat.
     * param: Location start, Location destination
     * return: true tai false
     */
    bool move(const Location& start, const Location& destination);


private:

    vector<vector<shared_ptr<char>>> board_;
};

#endif // GAMEBOARD_HH
