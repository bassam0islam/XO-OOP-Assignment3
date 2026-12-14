
#include "SUS_Game.h"

namespace bgf {

SUSBoard::SUSBoard(char blank)
    : Board<char>(3, 3, blank), empty_cell(blank) {}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (n_moves >= 9)
        return false;

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != empty_cell)
        return false;

    if (sym != 'S' && sym != 'U')
        return false;

    int before = count_sus();

    board[x][y] = sym;
    n_moves++;

    int after = count_sus();

    int player = (sym == 'S') ? 0 : 1;
    scores[player] += after - before;

    return true;
}

int SUSBoard::count_sus() const {
    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == 'S' &&
            board[i][1] == 'U' &&
            board[i][2] == 'S')
            count++;

        if (board[0][i] == 'S' &&
            board[1][i] == 'U' &&
            board[2][i] == 'S')
            count++;
    }

    if (board[0][0] == 'S' &&
        board[1][1] == 'U' &&
        board[2][2] == 'S')
        count++;

    if (board[0][2] == 'S' &&
        board[1][1] == 'U' &&
        board[2][0] == 'S')
        count++;

    return count;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves < 9)
        return false;

    int id = (player.get_symbol() == 'S') ? 0 : 1;

    return scores[id] > scores[1 - id];
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves < 9)
        return false;

    int id = (player.get_symbol() == 'S') ? 0 : 1;

    return scores[id] < scores[1 - id];
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    if (n_moves < 9)
        return false;

    return scores[0] == scores[1];
}

}
