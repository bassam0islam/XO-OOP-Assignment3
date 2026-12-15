
#include "ConnectFour_Game.h"

namespace bgf {

ConnectFourBoard::ConnectFourBoard(char blank)
    : Board<char>(6, 7, blank), empty_cell(blank) {}

bool ConnectFourBoard::update_board(const Move<char>& move) {
    int y = move.get_y();
    char sym = move.get_symbol();

    if (y < 0 || y >= 7)
        return false;

    if (board[0][y] != empty_cell)
        return false;

    for (int i = 5; i >= 0; i--) {
        if (board[i][y] == empty_cell) {
            board[i][y] = sym;
            n_moves++;
            return true;
        }
    }

    return false;
}

bool ConnectFourBoard::is_win(const Player<char>& player) const {
    char sym = player.get_symbol();

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < 4; i++) {
        for (int r = 0; r < 6; r++) {
            for (int c = 0; c < 7; c++) {

                int count = 0;

                for (int j = 0; j < 4; j++) {
                    int x = r + dx[i] * j;
                    int y = c + dy[i] * j;

                    if (x >= 0 && x < 6 &&
                        y >= 0 && y < 7 &&
                        board[x][y] == sym) {
                        count++;
                    }
                }

                if (count == 4)
                    return true;
            }
        }
    }

    return false;
}

bool ConnectFourBoard::is_lose(const Player<char>& player) const {
    return false;
}

bool ConnectFourBoard::is_draw(const Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

}
