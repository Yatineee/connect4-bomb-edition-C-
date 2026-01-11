#include "../../include/domain/Player.hpp"
#include <utility>

Player::Player(Color color, std::string name)
    : color_(color), name_(std::move(name)) {}

Color Player::color() const noexcept { return color_; }
const std::string& Player::name() const noexcept { return name_; }
int Player::bombedConnect4Count() const noexcept { return bombed_count_; }
void Player::incBombed() noexcept { ++bombed_count_; }
