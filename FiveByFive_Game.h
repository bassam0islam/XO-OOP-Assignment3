#ifndef FIVE_BY_FIVE_GAME_H
#define FIVE_BY_FIVE_GAME_H

#include "BoardGame_Framework.h"

namespace bgf {

class FiveByFiveBoard : public Board<char>{
public:
    FiveByFiveBoard(char blank = '.');
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
};

}

#endif