#include "../../include/domain/Board.hpp"
#include <algorithm>

Board::Board(int rows, int cols)
    : rows_(rows), cols_(cols), grid_(rows, std::vector<Color>(cols, Color::None)) {}

bool Board::canDrop(int col) const {
    if (col < 0 || col >= cols_) return false;
    return grid_[0][col] == Color::None;
}

int Board::drop(int col, Color c) {
    if (!canDrop(col)) return -1;
    for (int r = rows_ - 1; r >= 0; --r) {
        if (grid_[r][col] == Color::None) {
            grid_[r][col] = c;
            return r;
        }
    }
    return -1;
}

static bool four_from(const std::vector<std::vector<Color>>& g, int r, int c, int dr, int dc,
                      std::vector<std::pair<int,int>>& out) {
    const int R = (int)g.size(), C = (int)g[0].size();
    Color me = g[r][c];
    if (me == Color::None) return false;
    out.clear();
    for (int k = 0; k < 4; ++k) {
        int rr = r + k*dr, cc = c + k*dc;
        if (rr < 0 || rr >= R || cc < 0 || cc >= C) return false;
        if (g[rr][cc] != me) return false;
        out.emplace_back(rr, cc);
    }
    return true;
}

std::vector<std::vector<std::pair<int,int>>> Board::findAllConnect4() const {
    std::vector<std::vector<std::pair<int,int>>> res;
    std::vector<std::pair<int,int>> buf;
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (grid_[r][c] == Color::None) continue;
            // 右、下、右下、右上
            if (four_from(grid_, r, c, 0, 1, buf))  res.push_back(buf);
            if (four_from(grid_, r, c, 1, 0, buf))  res.push_back(buf);
            if (four_from(grid_, r, c, 1, 1, buf))  res.push_back(buf);
            if (four_from(grid_, r, c,-1, 1, buf))  res.push_back(buf);
        }
    }
    return res;
}

void Board::removeCells(const std::vector<std::pair<int,int>>& cells) {
    for (auto [r,c] : cells) {
        if (r>=0 && r<rows_ && c>=0 && c<cols_) grid_[r][c] = Color::None;
    }
}

void Board::applyGravity() {
    for (int c = 0; c < cols_; ++c) {
        int write = rows_ - 1;
        for (int r = rows_ - 1; r >= 0; --r) {
            if (grid_[r][c] != Color::None) {
                if (r != write) {
                    grid_[write][c] = grid_[r][c];
                    grid_[r][c] = Color::None;
                }
                --write;
            }
        }
    }
}

// 可选：如果你在 Game 里用了 isFull()
bool Board::isFull() const {
    for (int c = 0; c < cols_; ++c) {
        if (grid_[0][c] == Color::None) return false;
    }
    return true;
}
