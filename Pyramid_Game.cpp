#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

namespace {
bgf::PlayerType ask_type(const std::string& name) {
    std::cout << "Choose " << name << " type (1 human, 2 random): ";
    int value;
    while (!(std::cin >> value) || value < 1 || value > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter 1 or 2: ";
    }
    return value == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol) {
    std::cout << "Enter " << label << " name: ";
    std::string name;
    std::getline(std::cin >> std::ws, name);
    const auto type = ask_type(label);
    if (type == bgf::PlayerType::RANDOM)
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    return std::make_shared<bgf::Player<char>>(name, symbol, type);
}

bool is_pyramid_cell(int row, int column) {
    if (row == 0) return column == 2;
    if (row == 1) return column >= 1 && column <= 3;
    if (row == 2) return column >= 0 && column <= 4;
    return false;
}
}

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ') {}

bool PyramidBoard::valid_cell(int row, int column) const {
    return in_bounds(row, column) && is_pyramid_cell(row, column);
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    const int r = move.get_x(), c = move.get_y();
    const char symbol = move.get_symbol();
    if (!valid_cell(r, c) || board[r][c] != ' ' || (symbol != 'X' && symbol != 'O')) return false;
    board[r][c] = symbol;
    ++n_moves;
    return true;
}

bool PyramidBoard::has_three(char symbol) const {
    const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            for (const auto& d : directions) {
                const int end_r = r + 2 * d[0], end_c = c + 2 * d[1];
                if (!valid_cell(r, c) || !valid_cell(end_r, end_c)) continue;
                if (board[r][c] == symbol && board[r+d[0]][c+d[1]] == symbol &&
                    board[end_r][end_c] == symbol) return true;
            }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const { return n_moves == 9; }

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            if (valid_cell(r, c) && board[r][c] == ' ')
                moves.emplace_back(r, c, symbol);
    return moves;
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    auto shown = board;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            if (!valid_cell(r, c)) shown[r][c] = '#';
    return shown;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    return {make_player("Player X", 'X'), make_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column: ";
    if (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
