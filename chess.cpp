#include <iostream>
#include <string>
#include <cmath>
#include <cctype>

using namespace std;

char board[8][8] = {
    {'r','n','b','q','k','b','n','r'},
    {'p','p','p','p','p','p','p','p'},
    {'.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.'},
    {'P','P','P','P','P','P','P','P'},
    {'R','N','B','Q','K','B','N','R'}
};

void printBoard() {
    cout << "\n  a b c d e f g h\n";
    for (int r = 0; r < 8; r++) {
        cout << 8 - r << " ";
        for (int c = 0; c < 8; c++) {
            cout << board[r][c] << " ";
        }
        cout << 8 - r << "\n";
    }
    cout << "  a b c d e f g h\n\n";
}

bool isPathClear(int r1, int c1, int r2, int c2) {
    int dr = (r2 > r1) ? 1 : (r2 < r1 ? -1 : 0);
    int dc = (c2 > c1) ? 1 : (c2 < c1 ? -1 : 0);
    int r = r1 + dr, c = c1 + dc;

    while (r != r2 || c != c2) {
        if (board[r][c] != '.') return false;
        r += dr;
        c += dc;
    }
    return true;
}

bool isValidMove(int r1, int c1, int r2, int c2, bool whiteTurn) {
    if (r1 < 0 || r1 > 7 || c1 < 0 || c1 > 7 || r2 < 0 || r2 > 7 || c2 < 0 || c2 > 7)
        return false;

    char p = board[r1][c1];
    char target = board[r2][c2];

    if (p == '.') return false;
    if (whiteTurn && !isupper(p)) return false;
    if (!whiteTurn && !islower(p)) return false;
    if (target != '.' && (isupper(p) == isupper(target))) return false;

    int dr = r2 - r1;
    int dc = abs(c2 - c1);
    char type = tolower(p);

    if (type == 'p') {
        int dir = whiteTurn ? -1 : 1;
        int startRow = whiteTurn ? 6 : 1;
        if (dc == 0 && dr == dir && target == '.') return true;
        if (dc == 0 && r1 == startRow && dr == 2 * dir && board[r1 + dir][c1] == '.' && target == '.') return true;
        if (dc == 1 && dr == dir && target != '.') return true;
        return false;
    }
    if (type == 'r') return (r1 == r2 || c1 == c2) && isPathClear(r1, c1, r2, c2);
    if (type == 'n') return (abs(dr) == 2 && dc == 1) || (abs(dr) == 1 && dc == 2);
    if (type == 'b') return (abs(dr) == dc) && isPathClear(r1, c1, r2, c2);
    if (type == 'q') return (r1 == r2 || c1 == c2 || abs(dr) == dc) && isPathClear(r1, c1, r2, c2);
    if (type == 'k') return abs(dr) <= 1 && dc <= 1;

    return false;
}

int main() {
    bool whiteTurn = true;
    string from, to;

    cout << "=== Simple CLI Chess ===\n";
    cout << "White = UPPERCASE | Black = lowercase\n";
    cout << "Enter moves like: e2 e4 (or type 'quit')\n";

    while (true) {
        printBoard();
        cout << (whiteTurn ? "White" : "Black") << "'s move: ";
        cin >> from;
        if (from == "quit") break;
        cin >> to;

        if (from.length() != 2 || to.length() != 2) {
            cout << "Invalid format. Use e2 e4.\n";
            continue;
        }

        int r1 = 8 - (from[1] - '0'), c1 = tolower(from[0]) - 'a';
        int r2 = 8 - (to[1] - '0'),   c2 = tolower(to[0]) - 'a';

        if (!isValidMove(r1, c1, r2, c2, whiteTurn)) {
            cout << "Illegal move. Try again.\n";
            continue;
        }

        char captured = board[r2][c2];
        board[r2][c2] = board[r1][c1];
        board[r1][c1] = '.';

        // auto-promote pawn to Queen
        if (board[r2][c2] == 'P' && r2 == 0) board[r2][c2] = 'Q';
        if (board[r2][c2] == 'p' && r2 == 7) board[r2][c2] = 'q';

        // win by capturing the opponent's King
        if (captured == 'k' || captured == 'K') {
            printBoard();
            cout << (whiteTurn ? "White" : "Black") << " wins!\n";
            break;
        }

        whiteTurn = !whiteTurn;
    }

    return 0;
}