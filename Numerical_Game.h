#pragma once

#include "BoardGame_Framework.h"

class NumericalBoard : public bgf::Board<int> {
private:
    bool used[10]{};
    int last_player = 0;
    bool has_fifteen_line() const;

public:
    NumericalBoard();
    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int player_id) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();
    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};

