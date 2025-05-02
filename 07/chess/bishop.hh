#ifndef BISHOP_HH
#define BISHOP_HH

#include "chesspiece.hh"

/**
 * @brief Luokka Lähetti
 * Lähetti voi liikkua diagonaalisesti niin pitkälle kuin sillä on tilaa.
 * Lähetti voi myös siirtyä varattuun ruutuun syöden siinä olevan nappulan.
 *
 * Ohjelman kirjoittaja
 * Nimi: Niklas Sahakangas
 * Opiskelijanumero: 152132729
 * Käyttäjätunnus: sknisa
 * E-Mail: niklas.sahakangas@tuni.fi
 * Palautteen kieli (fi/en): fi
 */
class Bishop : public ChessPiece
{
public:
    Bishop(ChessColor col);
    virtual ~Bishop() = default;

    /**
     * @brief get_allowed_moves
     * Laskee ja palauttaa kaikki tornin sallitut siirrot.
     * Lähetti voi liikkua diagonaalisesti,kunnes se kohtaa toisen nappulan
     * tai pelilaudan reunat.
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

#endif // BISHOP_HH
