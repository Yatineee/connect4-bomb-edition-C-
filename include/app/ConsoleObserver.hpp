// #pragma once
// #include "IGameObserver.hpp"
// #include <iostream>

// class ConsoleObserver : public IGameObserver {
// public:
//     void onMovePlayed(int col, int row, Color by) override;
//     void onConnect4Found(const std::vector<std::pair<int,int>>& cells, Color by) override;
//     void onBombResolved(bool bombed, double probUsed) override;
//     void onBoardChanged() override;
//     void onWin(Color winner) override;
//     void onDraw() override;
// };
#pragma once
#include <vector>
#include <utility>
#include <iostream>
#include "../domain/RandomBombPolicy.hpp"
#include "../domain/Player.hpp"
#include "IGameObserver.hpp"
#include "../domain/Board.hpp"
#include "../domain/Color.hpp"
#include "Game.hpp"

class ConsoleObserver : public IGameObserver {
public:
    ConsoleObserver(const Board& board, const Game& game)
        : board_(board), game_(game), nextProb_(game.nextBombProb()) {}
    void onMovePlayed(int col, int row, Color by) override;
    void onConnect4Found(const std::vector<std::pair<int,int>>& cells, Color by) override;
    void onBombResolved(bool bombed, double probUsed, double nextProb) override;
    void onBoardChanged() override;
    void onWin(Color winner) override;
    void onDraw() override;

private:
    const Board& board_;
    const Game& game_;
    double nextProb_ = 0.0;
    bool gameOver_ = false;
    void printBoard() const;
    void printHUD() const;
    static char glyph(Color c) {
        switch (c) {
            case Color::Red:    return 'R';
            case Color::Yellow: return 'Y';
            default:            return '.';
        }
    }
};
