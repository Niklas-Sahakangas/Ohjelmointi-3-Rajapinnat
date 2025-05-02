#include "queen.hh"

Queen::Queen(ChessColor col) : ChessPiece(col, QUEEN, "queen")
{

}


set<Coord> Queen::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    auto [row, col] = get_position();

    // Liike diagonaalisesti
    // Liike oikealle/ylös
    for (int i = 1; row - i >= 0 && col + i < 8; ++i) {
        Coord dest = {row - i, col + i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr)break;
    }

    // Liike vasemmalle/ylös
    for (int i = 1; row - i >= 0 and col - i >= 0; ++i) {
        Coord dest = {row + i, col + i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Liike alas/oikealle
    for (int i = 1; row + i < 8 and col + i < 8; ++i) {
        Coord dest = {row + i, col + i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }

    // Liike alas/vasemmalle
    for (int i = 1; row + i < 8 and col - i >= 0; ++i) {
        Coord dest = {row + i, col - i};
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        check_move(board, dest, moves);
        if (piece != nullptr) break;
    }
    // Suorat liikkeet Rook nappulan mukaisesti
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

void Queen::check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const
{
    // Add the move, if the square is in bounds, it's empty or there is an enemy piece
    if (board.coord_in_bounds(dest))
    {
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        if (piece == nullptr || piece->get_color() != get_color())
        {
            moves.insert(dest);
        }
    }
}
