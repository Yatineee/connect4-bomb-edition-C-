#pragma once
#include <vector>
#include <cstddef>
#include <utility>
#include "IBombPolicy.hpp"

class SequenceBombPolicy : public IBombPolicy {
public:
    SequenceBombPolicy(std::vector<bool> bombSeq,
                       std::vector<double> probSeq,
                       double defaultProb = 0.0)
        : bombSeq_(std::move(bombSeq)),
          probSeq_(std::move(probSeq)),
          defaultProb_(defaultProb)
    {
        // ✅ 让 HUD 在第一步就显示“写死的下一次概率”
        currentProb_ = !probSeq_.empty() ? probSeq_[0] : defaultProb_;
    }

    BombResult roll() override;
    double currentProb() const noexcept override;

private:
    std::vector<bool> bombSeq_;
    std::vector<double> probSeq_;
    std::size_t index_ = 0;

    double defaultProb_ = 0.0;
    double currentProb_ = 0.0; // ✅ HUD uses this
};
