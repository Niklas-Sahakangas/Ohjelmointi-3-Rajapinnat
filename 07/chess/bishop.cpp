#include "bishop.hh"

Bishop::Bishop(ChessColor col) : ChessPiece(col, BISHOP, "bishop")
{

}

set<Coord> Bishop::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    auto [row, col] = get_position();

    // Oikea-ylä
    for (int i = 1; row - i >= 0 && col + i < 8; ++i) {
        Coord dest = {row - i, col + i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Vasen-ylä
    for (int i = 1; row - i >= 0 && col - i >= 0; ++i) {
        Coord dest = {row - i, col - i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Oikea-ala
    for (int i = 1; row + i < 8 && col + i < 8; ++i) {
        Coord dest = {row + i, col + i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Vasen-ala
    for (int i = 1; row + i < 8 && col - i >= 0; ++i) {
        Coord dest = {row + i, col - i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    return moves;
}

void Bishop::check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const
{
    // Lisätään askel, jos seuraava piste on pelilaudalla ja seuraava piste on tyhjä
    if (board.coord_in_bounds(dest))
        {
            shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
            if (piece == nullptr || piece->get_color() != get_color())
            {
                moves.insert(dest);
            }
        }
}

