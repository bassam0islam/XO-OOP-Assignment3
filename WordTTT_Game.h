#ifndef WORD_TTT_GAME_H
#define WORD_TTT_GAME_H

#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>

namespace bgf {

class WordTTTBoard : public Board<char>{
private:
    std::unordered_set<std::string> dictionary;
    void load_dictionary(const std::string& path);
    bool has_valid_word() const;

public:
    WordTTTBoard(char blank = '.', const std::string& dict_path = "dic.txt");
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
};

}

#endif
