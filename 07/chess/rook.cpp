#include "rook.hh"

Rook::Rook(ChessColor col) : ChessPiece(col, ROOK, "rook")
{
}

set<Coord> Rook::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    auto [row, col] = get_position();

    // Liike oikealle
    for (int c = col + 1; c < 8; ++c) {
        Coord dest = {row, c};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Liike vasemmalle
    for (int c = col - 1; c >= 0; --c) {
        Coord dest = {row, c};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Liike alas
    for (int r = row + 1; r < 8; ++r) {
        Coord dest = {r, col};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Liike ylös
    for (int r = row - 1; r >= 0; --r) {
        Coord dest = {r, col};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    return moves;
}

void Rook::check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const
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
