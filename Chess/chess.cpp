#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

enum class PieceType {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
};

enum class Color {
    NONE, WHITE, BLACK
};

struct Piece {
    PieceType type;
    Color color;
};

struct Position {
    int row, col;
};

class Chess {
private:
    vector<vector<Piece>> board;
    Color currentTurn = Color::WHITE;

public:
    Chess() {
        board.resize(8, vector<Piece>(8, {PieceType::EMPTY, Color::NONE}));
        setupBoard();
    }

    void setupBoard() {
        // Pawns
        for (int i = 0; i < 8; i++) {
            board[1][i] = {PieceType::PAWN, Color::BLACK};
            board[6][i] = {PieceType::PAWN, Color::WHITE};
        }

        // Rooks
        board[0][0] = board[0][7] = {PieceType::ROOK, Color::BLACK};
        board[7][0] = board[7][7] = {PieceType::ROOK, Color::WHITE};

        // Knights
        board[0][1] = board[0][6] = {PieceType::KNIGHT, Color::BLACK};
        board[7][1] = board[7][6] = {PieceType::KNIGHT, Color::WHITE};

        // Bishops
        board[0][2] = board[0][5] = {PieceType::BISHOP, Color::BLACK};
        board[7][2] = board[7][5] = {PieceType::BISHOP, Color::WHITE};

        // Queens
        board[0][3] = {PieceType::QUEEN, Color::BLACK};
        board[7][3] = {PieceType::QUEEN, Color::WHITE};

        // Kings
        board[0][4] = {PieceType::KING, Color::BLACK};
        board[7][4] = {PieceType::KING, Color::WHITE};
    }

    char pieceSymbol(Piece p) {
        if (p.type == PieceType::EMPTY) return '.';

        char c;
        switch (p.type) {
            case PieceType::PAWN: c = 'P'; break;
            case PieceType::ROOK: c = 'R'; break;
            case PieceType::KNIGHT: c = 'N'; break;
            case PieceType::BISHOP: c = 'B'; break;
            case PieceType::QUEEN: c = 'Q'; break;
            case PieceType::KING: c = 'K'; break;
            default: c = '.';
        }

        if (p.color == Color::BLACK) c = tolower(c);
        return c;
    }

    void printBoard() {
        cout << "\n  a b c d e f g h\n";
        for (int i = 0; i < 8; i++) {
            cout << 8 - i << " ";
            for (int j = 0; j < 8; j++) {
                cout << pieceSymbol(board[i][j]) << " ";
            }
            cout << 8 - i << endl;
        }
        cout << "  a b c d e f g h\n\n";
    }

    Position parsePos(string s) {
        return {8 - (s[1] - '0'), s[0] - 'a'};
    }

    bool inside(Position p) {
        return p.row >= 0 && p.row < 8 && p.col >= 0 && p.col < 8;
    }

    bool validateMove(Position from, Position to) {
        if (!inside(from) || !inside(to)) return false;

        Piece piece = board[from.row][from.col];
        Piece target = board[to.row][to.col];

        if (piece.type == PieceType::EMPTY) return false;
        if (piece.color != currentTurn) return false;
        if (target.color == piece.color) return false;

        int dr = to.row - from.row;
        int dc = to.col - from.col;

        switch (piece.type) {
            case PieceType::PAWN: {
                int dir = (piece.color == Color::WHITE) ? -1 : 1;

                if (dc == 0 && dr == dir && target.type == PieceType::EMPTY)
                    return true;

                if (abs(dc) == 1 && dr == dir && target.type != PieceType::EMPTY)
                    return true;

                return false;
            }

            case PieceType::ROOK:
                return (dr == 0 || dc == 0);

            case PieceType::BISHOP:
                return abs(dr) == abs(dc);

            case PieceType::KNIGHT:
                return (abs(dr) == 2 && abs(dc) == 1) ||
                       (abs(dr) == 1 && abs(dc) == 2);

            case PieceType::QUEEN:
                return (dr == 0 || dc == 0 || abs(dr) == abs(dc));

            case PieceType::KING:
                return abs(dr) <= 1 && abs(dc) <= 1;

            default:
                return false;
        }
    }

    void movePiece(Position from, Position to) {
        board[to.row][to.col] = board[from.row][from.col];
        board[from.row][from.col] = {PieceType::EMPTY, Color::NONE};

        currentTurn = (currentTurn == Color::WHITE) ? Color::BLACK : Color::WHITE;
    }

    void gameLoop() {
        string from, to;

        while (true) {
            printBoard();
            cout << ((currentTurn == Color::WHITE) ? "White" : "Black")
                 << " move (example: e2 e4): ";

            cin >> from >> to;

            if (from == "exit") break;

            Position p1 = parsePos(from);
            Position p2 = parsePos(to);

            if (validateMove(p1, p2)) {
                movePiece(p1, p2);
            } else {
                cout << "Invalid move!\n";
            }
        }
    }
};

int main() {
    Chess game;
    game.gameLoop();
    return 0;
}
