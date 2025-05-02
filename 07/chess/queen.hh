#ifndef QUEEN_HH
#define QUEEN_HH

#include "rook.hh"

/**
 * @brief Luokka Kuningatar
 * Kuningatar voi liikkua vaaka- tai pystysuoraan tai diagonaalisesti haluamaansa suuntaan,
 * kunnes kohtaa esteen. Jos este on vihollisen nappula,
 * kuningatar voi liikkua sen ruutuun syöden nappulan.
 *
 * Ohjelman kirjoittaja
 * Nimi: Niklas Sahakangas
 * Opiskelijanumero: 152132729
 * Käyttäjätunnus: sknisa
 * E-Mail: niklas.sahakangas@tuni.fi
 * Palautteen kieli (fi/en): fi
 */
class Queen : public ChessPiece
{
public:
    Queen(ChessColor col);
    virtual ~Queen() = default;

    /**
     * @brief get_allowed_moves
     * Laskee ja palauttaa kaikki kuningattaren sallitut siirrot.
     * Kuningatar voi liikkua vaaka- tai pystysuoraan tai diagonaalisesti,
     * kunnes se kohtaa toisen nappulan tai pelilaudan reunat.
     * @param board pelilauta.
     * @return Sallitut siirrot
     */
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

    /**
     * @brief check_move
     * Tarkistaa, onko annettu siirto mahdollinen ja lisää sen sallituksi siirroksi.
     * @param board pelilauta
     * @param dest Kohderuutu
     * @param moves tietorakenne mahdollisista siirroista
     */
    void check_move(const ChessBoard &board, const Coord &dest, set <Coord> &moves) const;
private:

};

#endif // QUEEN_HH
