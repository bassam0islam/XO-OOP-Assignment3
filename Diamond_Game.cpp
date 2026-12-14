#include "Diamond_Game.h"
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

bool is_diamond_cell(int row, int column) {
    static const int first_column[5] = {2, 1, 0, 1, 2};
    static const int row_width[5] = {1, 3, 5, 3, 1};
    return row >= 0 && row < 5 && column >= first_column[row] &&
           column < first_column[row] + row_width[row];
}
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, ' ') {}

bool DiamondBoard::valid_cell(int row, int column) const {
    return in_bounds(row, column) && is_diamond_cell(row, column);
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    const int r = move.get_x(), c = move.get_y();
    const char symbol = move.get_symbol();
    if (!valid_cell(r, c) || board[r][c] != ' ' || (symbol != 'X' && symbol != 'O')) return false;
    board[r][c] = symbol;
    ++n_moves;
    return true;
}

bool DiamondBoard::has_diamond_win(char symbol) const {
    const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    struct Segment { int direction; int cells[4][2]; };
    std::vector<Segment> threes, fours;
    for (int length = 3; length <= 4; ++length) {
        for (int d = 0; d < 4; ++d) {
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 5; ++c) {
                    Segment segment{};
                    segment.direction = d;
                    bool filled = true;
                    for (int k = 0; k < length; ++k) {
                        const int rr = r + k * directions[d][0];
                        const int cc = c + k * directions[d][1];
                        if (!valid_cell(rr, cc) || board[rr][cc] != symbol) {
                            filled = false;
                            break;
                        }
                        segment.cells[k][0] = rr;
                        segment.cells[k][1] = cc;
                    }
                    if (filled) (length == 3 ? threes : fours).push_back(segment);
                }
            }
        }
    }
    for (const auto& three : threes)
        for (const auto& four : fours) {
            if (three.direction == four.direction) continue;
            for (int a = 0; a < 3; ++a)
                for (int b = 0; b < 4; ++b)
                    if (three.cells[a][0] == four.cells[b][0] &&
                        three.cells[a][1] == four.cells[b][1]) return true;
        }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_diamond_win(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>&) const { return n_moves == 13; }

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (valid_cell(r, c) && board[r][c] == ' ')
                moves.emplace_back(r, c, symbol);
    return moves;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    auto shown = board;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (!valid_cell(r, c)) shown[r][c] = '#';
    return shown;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    return {make_player("Player X", 'X'), make_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-4): ";
    if (!(std::cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
