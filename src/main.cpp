#include <iostream>
#include <string>
#include "app/GameApp.hpp"
#include "app/DemoRunner.hpp"

int main(int argc, char* argv[]) {
    if (argc >= 3 && std::string(argv[1]) == "--demo") {
        return DemoRunner::run(argv[2]);
    }

    GameApp app(std::cin, std::cout);
    return app.run(argc, argv);
}
