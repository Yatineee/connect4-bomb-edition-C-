// #include "../../include/app/ConsoleObserver.hpp"

// void ConsoleObserver::onMovePlayed(int col, int row, Color by) {
//     std::cout << "Move: " << (by == Color::Red ? "Red" : "Yellow")
//               << " -> col " << col << ", row " << row << "\n";
// }

// void ConsoleObserver::onConnect4Found(const std::vector<std::pair<int,int>>& cells, Color by) {
//     std::cout << "Connect-4 for " << (by == Color::Red ? "Red" : "Yellow")
//               << " with " << cells.size() << " cells\n";
// }

// void ConsoleObserver::onBombResolved(bool bombed, double probUsed) {
//     std::cout << "Bomb check prob=" << probUsed << " => "
//               << (bombed ? "BOOM" : "SAFE") << "\n";
// }

// void ConsoleObserver::onBoardChanged() {}
// void ConsoleObserver::onWin(Color winner) {
//     std::cout << "Winner: " << (winner == Color::Red ? "Red" : "Yellow") << "\n";
// }
// void ConsoleObserver::onDraw() { std::cout << "Draw\n"; }
#include "app/ConsoleObserver.hpp"
#include <iomanip>
using std::cout;

void ConsoleObserver::printHUD() const {
    cout << std::fixed << std::setprecision(2);

    cout << "\n[HUD] Next bomb prob: " << (nextProb_ * 100.0) << "%";
}


void ConsoleObserver::printBoard() const {
    if (!gameOver_) {
        cout << "The possible next moves are:";
        printHUD();
    } else {
        cout << "Final board:\n";
    }

    // 列表头
    cout << "\n    ";
    for (int c = 0; c < board_.cols(); ++c) cout << c << ' ';
    cout << "\n   ";
    for (int c = 0; c < board_.cols(); ++c) cout << "--";
    cout << '\n';

    // 棋盘
    for (int r = 0; r < board_.rows(); ++r) {
        cout << (r < 10 ? " " : "") << r << " |";
        for (int c = 0; c < board_.cols(); ++c) {
            cout << glyph(board_.at(r,c)) << ' ';
        }
        cout << '\n';
    }
    cout << '\n';
}


void ConsoleObserver::onMovePlayed(int col, int row, Color by) {
    cout << "Move: " << (by == Color::Red ? "Red" : "Yellow")
         << " -> col " << col << ", row " << row << "\n";
    printBoard();
}

void ConsoleObserver::onConnect4Found(const std::vector<std::pair<int,int>>& cells, Color by) {
    cout << "Connect-4 for " << (by == Color::Red ? "Red" : "Yellow")
         << " with " << cells.size() << " cells\n";
}


void ConsoleObserver::onBombResolved(bool bombed, double probUsed, double nextProb) {
    // ✅ Always update cached next probability for HUD correctness
    nextProb_ = nextProb;

    // ✅ Only print when bomb actually triggers
    if (!bombed) return;

    cout << "Bomb check prob=" << probUsed << " => BOOM"
         << " | next=" << (nextProb * 100.0) << "%\n";
}


// void ConsoleObserver::onBombResolved(bool bombed, double probUsed) {
//     cout << "Bomb check prob=" << probUsed << " => "
//          << (bombed ? "BOOM" : "SAFE") << "\n";
// }


void ConsoleObserver::onBoardChanged() {
    printBoard();
}

void ConsoleObserver::onWin(Color winner) {

    gameOver_ = true;
    cout << "Winner: " << (winner == Color::Red ? "Red" : "Yellow") << "\n";
    printBoard();
}



void ConsoleObserver::onDraw() {
    gameOver_ = true;
    cout << "Draw\n";
    printBoard();
}


// void ConsoleObserver::onDraw() {
//     cout << "Draw\n";
//     printBoard();
// }

