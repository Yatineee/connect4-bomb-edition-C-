// include/app/IGameObserver.hpp
#pragma once
#include <vector>
#include <utility>
#include "../domain/Color.hpp"

struct IGameObserver {
    virtual ~IGameObserver() = default;
    virtual void onMovePlayed(int col, int row, Color by) = 0;
    virtual void onConnect4Found(const std::vector<std::pair<int,int>>& cells, Color by) = 0;
    virtual void onBombResolved(bool bombed, double probUsed, double nextProb) = 0;
    virtual void onBoardChanged() = 0;
    virtual void onWin(Color winner) = 0;
    virtual void onDraw() = 0;
};
