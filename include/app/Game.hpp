// include/app/Game.hpp
#pragma once

#include "../domain/Board.hpp"
#include "../domain/Player.hpp"
#include "../domain/Color.hpp"
#include "../domain/IBombPolicy.hpp"   // ✅ 改为依赖抽象
#include "IGameObserver.hpp"

#include <memory>
#include <optional>
#include <vector>
#include <utility>   // for std::pair

class Game {
public:
    // ✅ 构造函数依赖 IBombPolicy，而不是 RandomBombPolicy
    Game(Board board, Player p1, Player p2, std::unique_ptr<IBombPolicy> policy);

    // try a move; return winner color if game ends; nullopt otherwise
    std::optional<Color> playMove(int col);

    const Board& board() const { return board_; }
    Color currentPlayerColor() const { return players_[turn_].color(); }
    void addObserver(IGameObserver* obs) { observers_.push_back(obs); }

    // 显示“下一次概率”（policy 的内部 prob 会在 roll() 后刷新）
    double nextBombProb() const {
        return bombPolicy_ ? bombPolicy_->currentProb() : 0.0;
    }

private:
    Board board_;
    Player players_[2];
    int turn_ = 0; // 0 或 1

    // ✅ 成员类型改为 IBombPolicy
    std::unique_ptr<IBombPolicy> bombPolicy_;

    std::vector<IGameObserver*> observers_;

    void notifyMove(int col, int row, Color by);
    void notifyConnect4(const std::vector<std::pair<int,int>>& cells, Color by);
    void notifyBomb(bool bombed, double probUsed, double nextProb);

    void notifyBoardChanged();
    void notifyWin(Color c);

    // optional optimization: check only around last move
    std::vector<std::vector<std::pair<int,int>>> findConnect4After(int lastRow, int lastCol) const;
};
