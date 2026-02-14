#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>

#define BOARD_WIDTH 8

using namespace std;

enum Piece { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
enum Color { NONE, WHITE, BLACK };

struct Square {
    Piece piece;
    Color color;
};

class ChessGame {
    Square board[BOARD_WIDTH][BOARD_WIDTH];
    Color turn;
    bool gameOver;
    Color winner;

public:
    ChessGame() {
        turn = WHITE;
        gameOver = false;
        winner = NONE;
        setupBoard();
    }

    void clearScreen() {  // 表示リセット
#ifdef _WIN32  // Windowsなら cls
        system("cls");
#else          // Macなど他OSなら clear
        system("clear");
#endif
    }

    void title() {
        clearScreen();
        cout << "=====================================================" << endl;
        cout << "||                                                 ||" << endl;
        cout << "||             CHESS x OTHELLO: OCHELLO            ||" << endl;
        cout << "||                                                 ||" << endl;
        cout << "=====================================================" << endl;
        cout << "\n[ HOW TO MOVE ]" << endl;
        cout << "  Enter coordinates like: 'e2 e4'" << endl;
        cout << "  (From-Square) [Space] (To-Square)" << endl;
        cout << "\n[ SPECIAL RULES ]" << endl;
        cout << "  1. Othello Flip: Capture enemy pieces by" << endl;
        cout << "     sandwiching them between your pieces." << endl;
        cout << "  2. Win Condition: Capture the King OR" << endl;
        cout << "     FLIP the King to your color!" << endl;
        cout << "  3. Normal chess move rules apply (No Promotion)." << endl;
        cout << "\n[ PIECES ]" << endl;
        cout << "  WHITE: UPPERCASE (P, R, N, B, Q, K)" << endl;
        cout << "  BLACK: lowercase (p, r, n, b, q, k)" << endl;
        cout << "\n=====================================================" << endl;
        cout << "                Press Enter to Start                 " << endl;
        cout << "=====================================================" << endl;
        cin.get();
    }

    void setupBoard() {
        Piece layout[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
        for (int i = 0; i < BOARD_WIDTH; i++) {
            board[0][i] = {layout[i], BLACK};
            board[1][i] = {PAWN, BLACK};
            for (int j = 2; j < 6; j++) board[j][i] = {EMPTY, NONE};
            board[6][i] = {PAWN, WHITE};
            board[7][i] = {layout[i], WHITE};
        }
    }

    void drawBoard() {
        clearScreen();
        cout << "   ========    Ochello    ========" << endl;
        cout << "    a   b   c   d   e   f   g   h" << endl;
        cout << "  +---+---+---+---+---+---+---+---+" << endl;
        for (int i = 0; i < BOARD_WIDTH; i++) {
            cout << BOARD_WIDTH - i << " | ";
            for (int j = 0; j < BOARD_WIDTH; j++) {
                if (board[i][j].piece == EMPTY) cout << "  | ";
                else {
                    char p;
                    switch (board[i][j].piece) {
                        case PAWN: p = 'P'; break;
                        case ROOK: p = 'R'; break;
                        case KNIGHT: p = 'N'; break;
                        case BISHOP: p = 'B'; break;
                        case QUEEN: p = 'Q'; break;
                        case KING: p = 'K'; break;
                    }
                    if (board[i][j].color == BLACK) p = (char)tolower(p);
                    cout << p << " | ";
                }
            }
            cout << 8 - i << endl;
            cout << "  +---+---+---+---+---+---+---+---+" << endl;
        }
        cout << "    a   b   c   d   e   f   g   h\n" << endl;
    }

    // オセロの反転ロジック
    void flipPieces(int x, int y, Color myColor) {
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        Color oppColor = (myColor == WHITE) ? BLACK : WHITE;

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i], ny = y + dy[i];
            vector<pair<int, int>> toFlip;

            while (nx >= 0 && nx < 8 && ny >= 0 && ny < 8 && board[ny][nx].color == oppColor) {
                toFlip.push_back({nx, ny});
                nx += dx[i];
                ny += dy[i];
            }

            if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8 && board[ny][nx].color == myColor) {
                for (auto p : toFlip) {
                    board[p.second][p.first].color = myColor;
                    if (board[p.second][p.first].piece == KING) {
                        gameOver = true;
                        winner = myColor;
                    }
                }
            }
        }
    }

    bool isPathClear(int x1, int y1, int x2, int y2) {
        int dx = (x2 > x1) ? 1 : (x2 < x1 ? -1 : 0);
        int dy = (y2 > y1) ? 1 : (y2 < y1 ? -1 : 0);
        int x = x1 + dx, y = y1 + dy;
        while (x != x2 || y != y2) {
            if (board[y][x].piece != EMPTY) return false;
            x += dx; y += dy;
        }
        return true;
    }

    bool isValidMove(int x1, int y1, int x2, int y2) {
        Square src = board[y1][x1];
        Square dest = board[y2][x2];
        int dx = abs(x2 - x1), dy = abs(y2 - y1);

        switch (src.piece) {
            case PAWN:
                if (src.color == WHITE) {
                    if (x1 == x2 && y2 == y1 - 1 && dest.piece == EMPTY) return true;
                    if (x1 == x2 && y1 == 6 && y2 == 4 && dest.piece == EMPTY && board[5][x1].piece == EMPTY) return true;
                    if (dx == 1 && y2 == y1 - 1 && dest.color == BLACK) return true;
                } else {
                    if (x1 == x2 && y2 == y1 + 1 && dest.piece == EMPTY) return true;
                    if (x1 == x2 && y1 == 1 && y2 == 3 && dest.piece == EMPTY && board[2][x1].piece == EMPTY) return true;
                    if (dx == 1 && y2 == y1 + 1 && dest.color == WHITE) return true;
                }
                return false;
            case ROOK: return (x1 == x2 || y1 == y2) && isPathClear(x1, y1, x2, y2);
            case KNIGHT: return (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
            case BISHOP: return (dx == dy) && isPathClear(x1, y1, x2, y2);
            case QUEEN: return (dx == dy || x1 == x2 || y1 == y2) && isPathClear(x1, y1, x2, y2);
            case KING: return dx <= 1 && dy <= 1;
            default: return false;
        }
    }

    bool movePiece(string from, string to) {
        if (from.length() < 2 || to.length() < 2) return false;
        int x1 = from[0] - 'a', y1 = 8 - (from[1] - '0');
        int x2 = to[0] - 'a', y2 = 8 - (to[1] - '0');

        if (x1 < 0 || x1 > 7 || y1 < 0 || y1 > 7 || x2 < 0 || x2 > 7 || y2 < 0 || y2 > 7) return false;
        if (board[y1][x1].color != turn || board[y2][x2].color == turn) return false;
        if (!isValidMove(x1, y1, x2, y2)) return false;

        // 直接取った場合の勝利判定
        if (board[y2][x2].piece == KING) { gameOver = true; winner = turn; }

        board[y2][x2] = board[y1][x1];
        board[y1][x1] = {EMPTY, NONE};
        
        // オセロルール
        flipPieces(x2, y2, turn);

        turn = (turn == WHITE) ? BLACK : WHITE;
        return true;
    }

    bool isGameOver() { return gameOver; }
    Color getWinner() { return winner; }
    Color getTurn() { return turn; }
};

int main() {
    bool totalExit = false;

    while (!totalExit) {
        ChessGame game;
        string from, to, lastMessage = "";

        game.title();

        // ゲーム本編ループ
        while (true) {
            game.drawBoard();
            if (game.isGameOver()) {
                cout << "!!! GAME OVER !!! WINNER: " << (game.getWinner() == WHITE ? "WHITE" : "BLACK") << endl;
                break;
            }
            if (!lastMessage.empty()) { cout << ">> " << lastMessage << endl; lastMessage = ""; }
            cout << (game.getTurn() == WHITE ? "WHITE (UPPER)" : "BLACK (lower)") << " turn: ";
            if (!(cin >> from >> to)) break;
            if (!game.movePiece(from, to)) lastMessage = "Invalid move!";
        }

        // --- リスタート・終了の選択 ---
        char choice;
        while (true) {
            cout << "\n[r] Restart  [e] Exit: ";
            cin >> choice;
            if (choice == 'r' || choice == 'R') {
                cin.ignore(); // タイトル画面のcin.get()のためのバッファクリア
                break; // 内側のループを抜けて、新しいChessGameを作成
            } else if (choice == 'e' || choice == 'E') {
                totalExit = true;
                break;
            } else {
                cout << "Invalid input. Please enter 'r' or 'e'." << endl;
            }
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}