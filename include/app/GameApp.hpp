#pragma once
#include <istream>
#include <ostream>

class GameApp {
public:
    GameApp(std::istream& in, std::ostream& out);

    // run the console application (argc/argv decide board size)
    int run(int argc, char* argv[]);

private:
    std::istream& in_;
    std::ostream& out_;

    // OO: encapsulate input & validation for board size
    struct BoardSize { int rows; int cols; };
    BoardSize chooseBoardSize(int argc, char* argv[]);

    // OO: encapsulate the game loop
    void runGameLoop(class Game& game);

    // helpers (still private, not in main)
    static BoardSize clampBoardSize(BoardSize s);
};
