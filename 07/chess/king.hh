#ifndef KING_HH
#define KING_HH

#include "chesspiece.hh"

/**
 * @brief The King class
 * Kuningas voi liikkua vaaka- tai pystysuoraan tai diagonaalisesti haluamaansa suuntaan,
 * yhden askeleen. Jos yhden askeleen päähän on vihollisen nappula,
 * kuningas voi liikkua sen ruutuun syöden nappulan.
 *
 * Ohjelman kirjoittaja
 * Nimi: Niklas Sahakangas
 * Opiskelijanumero: 152132729
 * Käyttäjätunnus: sknisa
 * E-Mail: niklas.sahakangas@tuni.fi
 * Palautteen kieli (fi/en): fi
 */
class King : public ChessPiece
{
public:
    King(ChessColor col);
    virtual ~King() = default;

    /**
     * @brief get_allowed_moves
     * Laskee ja palauttaa kaikki tornin sallitut siirrot.
     * Kuningas voi liikkua vaaka- tai pystysuoraan tai diagonaalisesti yhden askeleen.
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
    void check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const;

private:

};

#endif // KING_HH
