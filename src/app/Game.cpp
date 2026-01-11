// src/app/Game.cpp
#include "../../include/app/Game.hpp"
#include <set>
#include <utility>


// -- 构造函数：签名必须与 Game.hpp 一模一样 --
Game::Game(Board board, Player p1, Player p2, std::unique_ptr<IBombPolicy> policy)
    : board_(std::move(board)),
      players_{ std::move(p1), std::move(p2) },
      turn_(0),
      bombPolicy_(std::move(policy)) {}

// -- 回合逻辑 --
std::optional<Color> Game::playMove(int col) {
    if (!board_.canDrop(col)) {
        // 非法列 / 已满
        return std::nullopt;
    }

    int row = board_.drop(col, players_[turn_].color());
    notifyMove(col, row, players_[turn_].color());

    Color current = players_[turn_].color();

    // 先拿到所有连四，再过滤掉非当前玩家的（避免“对方也被结算”）
    auto allLines = board_.findAllConnect4();

    std::vector<std::vector<std::pair<int,int>>> lines;
    lines.reserve(allLines.size());

    for (const auto& cells : allLines) {
        if (cells.empty()) continue;

        Color owner = board_.at(cells[0].first, cells[0].second);
        if (owner == current) {
            lines.push_back(cells);
        }
    }

    if (!lines.empty()) {

        // 1) 通知：本回合发现了若干条 connect-4（可逐条通知，保留你 UI 的信息量）
        for (const auto& cells : lines) {
            notifyConnect4(cells, current);
        }

        // 2) 合并所有需要移除的格子（避免一次落子 roll 多次）
        std::set<std::pair<int,int>> unionCells;
        for (const auto& cells : lines) {
            for (const auto& pos : cells) {
                unionCells.insert(pos);
            }
        }

        // 3) 只 roll 一次 bomb
    auto br = bombPolicy_->roll();
    notifyBomb(br.bombed, br.probUsed, bombPolicy_->currentProb());



        if (br.bombed) {
            // set -> vector，复用你现有 removeCells 接口
            std::vector<std::pair<int,int>> toRemove;
            toRemove.reserve(unionCells.size());
            for (const auto& p : unionCells) toRemove.push_back(p);

            board_.removeCells(toRemove);
            board_.applyGravity();
            notifyBoardChanged();

            // ✅ 按你们规则：爆炸+塌落后不做链式结算，本回合结束继续走后续流程
        } else {
            notifyWin(current);
            return current;
        }
    }



    // 和棋
    if (board_.isFull()) {
        return Color::None;
    }

    // 轮换
    turn_ = 1 - turn_;
    return std::nullopt;
}

// ---- 通知 ----
void Game::notifyMove(int col, int row, Color by) {
    for (auto* o : observers_) o->onMovePlayed(col, row, by);
}
void Game::notifyConnect4(const std::vector<std::pair<int,int>>& cells, Color by) {
    for (auto* o : observers_) o->onConnect4Found(cells, by);
}
void Game::notifyBomb(bool bombed, double probUsed, double nextProb) {
    for (auto* o : observers_) o->onBombResolved(bombed, probUsed, nextProb);
}

void Game::notifyBoardChanged() {
    for (auto* o : observers_) o->onBoardChanged();
}
void Game::notifyWin(Color c) {
    for (auto* o : observers_) o->onWin(c);
}

// 可选优化占位，先返回空
std::vector<std::vector<std::pair<int,int>>>
Game::findConnect4After(int, int) const {
    return board_.findAllConnect4();
}
