
#ifndef SUS_GAME_H
#define SUS_GAME_H

#include "BoardGame_Framework.h"

namespace bgf {

class SUSBoard : public Board<char> {
private:
    int scores[2] = {0, 0};
    char empty_cell;

    int count_sus() const;

public:
    SUSBoard(char blank = '.');

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_lose(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;
};

}

#endif
