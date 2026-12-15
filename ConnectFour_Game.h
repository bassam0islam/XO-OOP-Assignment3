
#ifndef CONNECT_FOUR_GAME_H
#define CONNECT_FOUR_GAME_H

#include "BoardGame_Framework.h"

namespace bgf {

class ConnectFourBoard : public Board<char> {
private:
    char empty_cell;

public:
    ConnectFourBoard(char blank = '.');

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_lose(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;
};

}

#endif
