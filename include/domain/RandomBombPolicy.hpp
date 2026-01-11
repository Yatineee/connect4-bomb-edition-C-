
#pragma once
#include <random>
#include "IBombPolicy.hpp"

class RandomBombPolicy : public IBombPolicy {
public:
    explicit RandomBombPolicy(double initial = 0.25,
                              double low=0.10, double high=0.60,
                              uint32_t seed = std::random_device{}());
    BombResult roll() override;
    double currentProb() const noexcept override;
private:
    double prob_, low_, high_;
    std::mt19937 rng_;
};



// // include/domain/BombPolicy.hpp
// #pragma once
// #include <random>

// // 决定：当前这条 connect-4 是否会被炸；以及用完后刷新下一次的概率
// // decides whether the current connect-4 will be bombed; refreshes probability after use
// class BombPolicy {
// public:
//     explicit BombPolicy(double initialProb = 0.25)
//         : prob_(initialProb), rng_(std::random_device{}()) {}

//     // 判定：本次是否爆炸
//     // decides whether to bomb this time
//     bool willBombThisTime() {
//         std::bernoulli_distribution dist(prob_);
//         bool hit = dist(rng_);
//         refresh(); // 用一次就刷新下一次概率 Refresh probability after each use
//         return hit;
//     }

//     double currentProb() const noexcept { return prob_; }

// private:
//     double prob_;
//     std::mt19937 rng_;

//     void refresh() {
//         // your own "random refresh rule": e.g., uniform [0.0, 1.0]
//         // Hahahah I means, some times the possiblity would also be 0 or 1. That's funny~
//         std::uniform_real_distribution<double> uni(0.0, 1.0);
//         prob_ = uni(rng_);
//     }
// };
