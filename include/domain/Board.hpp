// include/domain/Board.hpp
#pragma once
#include "Color.hpp"
#include <vector>
#include <utility>

class Board {
public:
    Board(int rows = 6, int cols = 7);

    int  rows() const noexcept { return rows_; }
    int  cols() const noexcept { return cols_; }

    bool canDrop(int col) const;
    // 返回落子行号；若列满返回 -1
    int  drop(int col, Color c);

    // 检测当前棋盘所有 4 连；每组是一条 4 连的坐标集合
    std::vector<std::vector<std::pair<int,int>>> findAllConnect4() const;

    void removeCells(const std::vector<std::pair<int,int>>& cells);
    void applyGravity();
    bool isFull() const;


    Color at(int r, int c) const { return grid_[r][c]; }

private:
    int rows_, cols_;
    std::vector<std::vector<Color>> grid_;

    bool inBounds(int r, int c) const {
        return r >= 0 && r < rows_ && c >= 0 && c < cols_;
    }
};
