#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

namespace bgf {

FiveByFiveBoard::FiveByFiveBoard(char blank) : Board<char>(5, 5, blank){}

bool FiveByFiveBoard::update_board(const Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(n_moves >= 24){
        return false;
    }
    if(x >= rows){
        return false;
    }
    if(y >= columns){
        return false;
    }
    if(x < 0){
        return false;
    }
    if(y < 0){
        return false;
    }
    if(board[x][y] != '.'){
        return false;
    }
    board[x][y] = sym;
    n_moves += 1;
    return true;
}

bool FiveByFiveBoard::is_win(const Player<char>& player) const{
    int player1_score = 0;
    int player2_score = 0;

    for(size_t i = 0; i < 5; i++){
        for(size_t j = 0; j < 3; j++){
            if(board[i][j] != '.' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]){
                if(board[i][j] == 'X' || board[i][j] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j] == 'O' || board[i][j] == 'o'){
                    player2_score += 1;
                }
            }
        }
    }

    for(size_t i = 0; i < 3; i++){
        for(size_t j = 0; j < 5; j++){
            if(board[i][j] != '.' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j]){
                if(board[i][j] == 'X' || board[i][j] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j] == 'O' || board[i][j] == 'o'){
                    player2_score += 1;
                }
            }
        }
    }

    for(size_t i = 0; i < 3; i++){
        for(size_t j = 0; j < 3; j++){
            if(board[i][j] != '.' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2]){
                if(board[i][j] == 'X' || board[i][j] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j] == 'O' || board[i][j] == 'o'){
                    player2_score += 1;
                }
            }
            if(board[i][j + 2] != '.' && board[i][j + 2] == board[i + 1][j + 1] && board[i][j + 2] == board[i + 2][j]){
                if(board[i][j + 2] == 'X' || board[i][j + 2] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j + 2] == 'O' || board[i][j + 2] == 'o'){
                    player2_score += 1;
                }
            }
        }
    }

    if(n_moves < 24){
        return false;
    }

    char sym = player.get_symbol();
    if(sym == 'X' || sym == 'x'){
        return player1_score > player2_score;
    }
    if(sym == 'O' || sym == 'o'){
        return player2_score > player1_score;
    }

    return false;
}

bool FiveByFiveBoard::is_lose(const Player<char>& player) const{
    if(n_moves < 24){
        return false;
    }
    return !is_win(player) && !is_draw(player);
}

bool FiveByFiveBoard::is_draw(const Player<char>& player) const{
    (void)player;
    int player1_score = 0;
    int player2_score = 0;

    for(size_t i = 0; i < 5; i++){
        for(size_t j = 0; j < 3; j++){
            if(board[i][j] != '.' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]){
                if(board[i][j] == 'X' || board[i][j] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j] == 'O' || board[i][j] == 'o'){
                    player2_score += 1;
                }
            }
        }
    }

    for(size_t i = 0; i < 3; i++){
        for(size_t j = 0; j < 5; j++){
            if(board[i][j] != '.' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j]){
                if(board[i][j] == 'X' || board[i][j] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j] == 'O' || board[i][j] == 'o'){
                    player2_score += 1;
                }
            }
        }
    }

    for(size_t i = 0; i < 3; i++){
        for(size_t j = 0; j < 3; j++){
            if(board[i][j] != '.' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2]){
                if(board[i][j] == 'X' || board[i][j] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j] == 'O' || board[i][j] == 'o'){
                    player2_score += 1;
                }
            }
            if(board[i][j + 2] != '.' && board[i][j + 2] == board[i + 1][j + 1] && board[i][j + 2] == board[i + 2][j]){
                if(board[i][j + 2] == 'X' || board[i][j + 2] == 'x'){
                    player1_score += 1;
                }
                if(board[i][j + 2] == 'O' || board[i][j + 2] == 'o'){
                    player2_score += 1;
                }
            }
        }
    }

    if(n_moves < 24){
        return false;
    }

    return player1_score == player2_score;
}

}