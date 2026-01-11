#include "../../include/app/GameApp.hpp"

#include <string>
#include <sstream>
#include <memory>
#include <algorithm> // std::max
#include <iostream>  // only if you need std::getline with std::cin; we use in_

#include "../../include/domain/Board.hpp"
#include "../../include/domain/Player.hpp"
#include "../../include/domain/Color.hpp"
#include "../../include/domain/IBombPolicy.hpp"
#include "../../include/domain/RandomBombPolicy.hpp"
#include "../../include/app/Game.hpp"
#include "../../include/app/ConsoleObserver.hpp"

GameApp::GameApp(std::istream& in, std::ostream& out)
    : in_(in), out_(out) {}

static bool parseTwoIntsLine(const std::string& line, int& a, int& b) {
    std::istringstream iss(line);
    return (iss >> a >> b) && iss.eof();
}

GameApp::BoardSize GameApp::clampBoardSize(BoardSize s) {
    // Connect-4 needs at least 4x4
    s.rows = std::max(s.rows, 4);
    s.cols = std::max(s.cols, 4);
    return s;
}

GameApp::BoardSize GameApp::chooseBoardSize(int argc, char* argv[]) {
    BoardSize size{6, 7};

    // Prefer CLI: ./connect4 8 10
    if (argc >= 3) {
        try {
            size.rows = std::stoi(argv[1]);
            size.cols = std::stoi(argv[2]);
            return clampBoardSize(size);
        } catch (...) {
            out_ << "Invalid command-line board size. Using default 6x7.\n";
            return size;
        }
    }

    // Interactive: press Enter for default
    out_ << "=== Connect-4 (Bomb Edition) ===\n";
    out_ << "Board size (rows cols). Press Enter for default 6 7: ";

    std::string line;
    std::getline(in_, line);

    if (!line.empty()) {
        int r = 0, c = 0;
        if (parseTwoIntsLine(line, r, c)) {
            size = clampBoardSize({r, c});
        } else {
            out_ << "Invalid format. Using default 6x7.\n";
        }
    }
    return size;
}

void GameApp::runGameLoop(Game& game) {
    using std::string;

    while (true) {
        out_ << (game.currentPlayerColor() == Color::Red ? "[Red] " : "[Yellow] ")
             << "Your move (col or 'q'): ";

        string s;
        if (!(in_ >> s)) {
            out_ << "\nInput stream closed.\n";
            break;
        }

        if (s == "q" || s == "Q") {
            out_ << "Quit.\n";
            break;
        }

        int col = -1;
        try {
            col = std::stoi(s);
        } catch (...) {
            out_ << "Invalid input. Please enter a number.\n";
            continue;
        }

        auto res = game.playMove(col);
        if (res.has_value()) {
            if (*res == Color::None) {
                out_ << "Game ends with a draw.\n";
            } else {
                out_ << "Game over.\n";
            }
            break;
        }
    }
}

int GameApp::run(int argc, char* argv[]) {
    // 1) decide board size BEFORE creating the board (fixes your logic issue)
    auto size = chooseBoardSize(argc, argv);

    // 2) construct domain objects
    Board board{size.rows, size.cols};
    Player red{Color::Red, "Red"};
    Player yellow{Color::Yellow, "Yellow"};

    std::unique_ptr<IBombPolicy> policy =
        std::make_unique<RandomBombPolicy>(0.5, 0.0, 1.0);

    Game game{board, red, yellow, std::move(policy)};

    // 3) attach observer (presentation boundary)
    ConsoleObserver obs(game.board(), game);
    game.addObserver(&obs);

    // 4) now the header uses the REAL board size
    out_ << "\nBoard created: " << size.rows << "x" << size.cols << "\n";
    out_ << "Enter column index (0-" << game.board().cols() - 1 << "), or 'q' to quit.\n\n";

    // initial render
    obs.onBoardChanged();

    // 5) loop
    runGameLoop(game);
    return 0;
}
