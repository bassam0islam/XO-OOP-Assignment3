#include "FourByFour_Game.h"
#include <cstdlib>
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
}

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, ' ') {
    board[0][0] = board[0][1] = board[1][0] = board[1][1] = 'X';
    board[2][2] = board[2][3] = board[3][2] = board[3][3] = 'O';
    n_moves = 8;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    const auto origin = move.get_origin();
    const int to_r = move.get_x(), to_c = move.get_y();
    if (!origin || !in_bounds(to_r, to_c) || board[to_r][to_c] != ' ') return false;
    const int from_r = origin->first, from_c = origin->second;
    if (!in_bounds(from_r, from_c) || board[from_r][from_c] != move.get_symbol()) return false;
    const int distance = std::abs(to_r - from_r) + std::abs(to_c - from_c);
    if (distance != 1) return false;
    board[from_r][from_c] = ' ';
    board[to_r][to_c] = move.get_symbol();
    return true;
}

bool FourByFourBoard::has_three(char symbol) const {
    const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            for (const auto& d : directions) {
                const int end_r = r + 2 * d[0], end_c = c + 2 * d[1];
                if (end_r < 0 || end_r >= 4 || end_c < 0 || end_c >= 4) continue;
                if (board[r][c] == symbol && board[r+d[0]][c+d[1]] == symbol &&
                    board[end_r][end_c] == symbol) return true;
            }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    const char next_symbol = player.get_symbol() == 'X' ? 'O' : 'X';
    return get_valid_moves(next_symbol).empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int directions[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] != symbol) continue;
            for (const auto& d : directions) {
                const int nr = r + d[0], nc = c + d[1];
                if (in_bounds(nr, nc) && board[nr][nc] == ' ')
                    moves.emplace_back(nr, nc, symbol, r, c);
            }
        }
    return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    return {make_player("Player X", 'X'), make_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_r, from_c, to_r, to_c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter from-row from-column to-row to-column (0-3): ";
    if (!(std::cin >> from_r >> from_c >> to_r >> to_c) ||
        from_r < 0 || from_r > 3 || from_c < 0 || from_c > 3 ||
        to_r < 0 || to_r > 3 || to_c < 0 || to_c > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(to_r, to_c, player.get_symbol(), from_r, from_c);
}
