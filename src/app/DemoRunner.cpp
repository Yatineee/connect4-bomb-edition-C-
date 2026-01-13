#include "../../include/app/DemoRunner.hpp"
#include "../../include/app/Game.hpp"
#include "../../include/app/ConsoleObserver.hpp"
#include "../../include/domain/Board.hpp"
#include "../../include/domain/Player.hpp"
#include "../../include/domain/Color.hpp"
#include "../../include/domain/SequenceBombPolicy.hpp"

#include <iostream>
#include <memory>

int DemoRunner::run(const std::string& scenarioName) {
    // --- Scenario A: board size feature + safe win (no bomb) ---
    if (scenarioName == "s1_safe_win_4x4") {
        return runScenario(
            scenarioName,
            4, 4,
            /*moves*/ {0,1, 0,1, 0,1, 0},          // Red wins vertical in col 0
            /*bombSeq*/ {false},                   // first connect4 = SAFE
            /*probSeq*/ {0.50}                     // display only
        );
    }

    // --- Scenario B: bomb triggers then game continues (no immediate win) ---
    // 注意：你说“爆炸后不立即再算胜负”，所以这里只展示 BOOM + gravity + 继续下棋即可
    if (scenarioName == "s2_bomb_then_continue_6x7") {
        return runScenario(
            scenarioName,
            6, 7,
            /*moves*/ {2,2, 3,3 ,4, 5,5, 4,4, 3,2,2,1},  // 前 7 步形成 connect4 -> BOOM；后面继续下
            /*bombSeq*/ {true,false},                         // 第一次 connect4 = BOOM
            /*probSeq*/ {1.00, 0.00}                  // display onl
        );
    }

    std::cout << "Unknown scenario: " << scenarioName << "\n";
    std::cout << "Available: s1_safe_win_4x4, s2_bomb_then_continue_6x7\n";
    return 2;
}

int DemoRunner::runScenario(const std::string& name,
                            int rows, int cols,
                            const std::vector<int>& moves,
                            const std::vector<bool>& bombSeq,
                            const std::vector<double>& probSeq) {
    std::cout << "=== DEMO: " << name << " ===\n";
    std::cout << "Board: " << rows << "x" << cols << "\n\n";

    Board board{rows, cols};
    Player red{Color::Red, "Red"};
    Player yellow{Color::Yellow, "Yellow"};

    auto policy = std::make_unique<SequenceBombPolicy>(bombSeq, probSeq, /*next*/ 0.0);
    Game game{board, red, yellow, std::move(policy)};

    ConsoleObserver obs(game.board(), game);
    game.addObserver(&obs);

    obs.onBoardChanged();

    for (int col : moves) {
        auto res = game.playMove(col);
        if (res.has_value()) {
            // 你现在输出已经很干净，这里只补一句 demo 结束
            std::cout << "\n[DEMO] Game ended.\n";
            return 0;
        }
    }

    std::cout << "\n[DEMO] Moves exhausted (scenario finished without terminal state).\n";
    return 0;
}
