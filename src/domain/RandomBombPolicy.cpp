#include "../../include/domain/RandomBombPolicy.hpp"
#include <algorithm>
#include <random>

RandomBombPolicy::RandomBombPolicy(double initial, double low, double high, uint32_t seed)
    : prob_(initial), low_(low), high_(high), rng_(seed)
{
    // 规范化区间到 [0,1]，并确保 low_ <= high_
    low_  = std::clamp(low_,  0.0, 1.0);
    high_ = std::clamp(high_, 0.0, 1.0);
    if (low_ > high_) std::swap(low_, high_);

    // 初始概率也夹在区间内
    prob_ = std::clamp(prob_, low_, high_);
}

BombResult RandomBombPolicy::roll() {
    std::bernoulli_distribution coin(prob_);
    const bool hit   = coin(rng_);
    const double used = prob_;

    // 用完刷新下一次概率（均匀分布）
    std::uniform_real_distribution<double> uni(low_, high_);
    prob_ = uni(rng_);

    return BombResult{hit, used};
}

double RandomBombPolicy::currentProb() const noexcept {
    return prob_;
}
