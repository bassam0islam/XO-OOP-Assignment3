#include "Numerical_Game.h"
#include <iostream>
#include <limits>

namespace {
bgf::PlayerType prompt_group_player_type(const std::string& label) {
    std::cout << "choose " << label << " type:\n1. human\n2. random computer\n> ";
    int choice = 0;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "enter 1 or 2: ";
    }
    return choice == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

template <typename T>
std::shared_ptr<bgf::Player<T>> make_group_player(
    const std::string& label, T symbol, bgf::PlayerType type) {
    std::string name;
    std::cout << "enter " << label << " name: ";
    std::getline(std::cin >> std::ws, name);
    if (type == bgf::PlayerType::RANDOM)
        return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);
    return std::make_shared<bgf::Player<T>>(name, symbol, bgf::PlayerType::HUMAN);
}

bool read_coordinate(const char* prompt, int& value) {
    std::cout << prompt;
    if (std::cin >> value && value >= 0 && value <= 2) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "coordinates must be from 0 to 2\n";
    return false;
}
}

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    const int r = move.get_x(), c = move.get_y(), n = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != 0 || n < 1 || n > 9 || used[n]) return false;
    const int player_id = (n % 2 == 1) ? 1 : 2;

    board[r][c] = n;
    used[n] = true;
    last_player = player_id;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    const int r = move.get_x(), c = move.get_y(), n = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != n || n < 1 || n > 9) return false;
    board[r][c] = 0;
    used[n] = false;
    --n_moves;
    last_player = 0;
    return true;
}

bool NumericalBoard::has_fifteen_line() const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) return true;
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15) return true;
    }
    const bool main_diagonal = board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15;
    const bool other_diagonal = board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15;
    return main_diagonal || other_diagonal;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    return last_player == player.get_symbol() && has_fifteen_line();
}

bool NumericalBoard::is_draw(const bgf::Player<int>&) const { return n_moves == 9; }

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_id) const {
    std::vector<bgf::Move<int>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == 0)
                for (int n = 1; n <= 9; ++n)
                    if (!used[n] && ((player_id == 1 && n % 2 == 1) ||
                                     (player_id == 2 && n % 2 == 0)))
                        moves.emplace_back(r, c, n);
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    std::cout << "\n    ";
    for (int c = 0; c < static_cast<int>(matrix[0].size()); ++c)
        std::cout << std::setw(cell_width + 1) << c;
    std::cout << "\n   " << std::string((cell_width + 2) * matrix[0].size(), '-') << "\n";
    for (int r = 0; r < static_cast<int>(matrix.size()); ++r) {
        std::cout << std::setw(2) << r << " |";
        for (int c = 0; c < static_cast<int>(matrix[r].size()); ++c) {
            if (matrix[r][c] == 0) std::cout << std::setw(cell_width) << '.' << " |";
            else std::cout << std::setw(cell_width) << matrix[r][c] << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * matrix[r].size(), '-') << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto t1 = prompt_group_player_type("player 1 (odd numbers)");
    auto p1 = make_group_player<int>("player 1 (odd numbers)", 1, t1);
    auto t2 = prompt_group_player_type("player 2 (even numbers)");
    auto p2 = make_group_player<int>("player 2 (even numbers)", 2, t2);
    return { p1, p2 };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int r, c, n;
    std::cout << "\n" << player.get_name() << " (" << (player.get_symbol() == 1 ? "odd" : "even")
              << "), choose a cell and your unused number\n";
    if (!read_coordinate("row (0-2): ", r) || !read_coordinate("column (0-2): ", c)) return std::nullopt;
    std::cout << "number (1-9; " << (player.get_symbol() == 1 ? "odd" : "even") << "): ";
    if (!(std::cin >> n) || n < 1 || n > 9 || n % 2 != player.get_symbol() % 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(r, c, n);
}

