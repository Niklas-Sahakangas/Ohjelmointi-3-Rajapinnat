#ifndef ROOK_HH
#define ROOK_HH

#include "chesspiece.hh"

/**
 * @brief Luokka Rook
 *
 * Torni voi liikkua vaaka- tai pystysuunnassa niin pitkälle kuin sillä on tilaa.
 * Torni voi myös siirtyä varattuun ruutuun syöden siinä olevan nappulan.
 *
 * Ohjelman kirjoittaja
 * Nimi: Niklas Sahakangas
 * Opiskelijanumero: 152132729
 * Käyttäjätunnus: sknisa
 * E-Mail: niklas.sahakangas@tuni.fi
 * Palautteen kieli (fi/en): fi
 */
class Rook : public ChessPiece
{
public:
    Rook(ChessColor col);
    virtual ~Rook() = default;


    /**
     * @brief get_allowed_moves
     * Laskee ja palauttaa kaikki tornin sallitut siirrot.
     * Torni voi liikkua vaaka- tai pystysuunnassa,
     * kunnes se kohtaa toisen nappulan tai pelilaudan reunat.
     * @param board pelilauta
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

#endif // ROOK_HH
