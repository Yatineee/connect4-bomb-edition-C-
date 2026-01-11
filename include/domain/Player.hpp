#pragma once
#include <string>
#include "Color.hpp"

class Player {
public:
    explicit Player(Color color, std::string name = "");
    Color color() const noexcept;
    const std::string& name() const noexcept;
    int bombedConnect4Count() const noexcept;
    void incBombed() noexcept;

private:
    Color color_;
    std::string name_;
    int bombed_count_ = 0;
};
