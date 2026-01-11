#include <iostream>
#include "app/GameApp.hpp"

int main(int argc, char* argv[]) {
    GameApp app(std::cin, std::cout);
    return app.run(argc, argv);
}
