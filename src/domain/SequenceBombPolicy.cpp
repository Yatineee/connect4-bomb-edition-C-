#include "../../include/domain/SequenceBombPolicy.hpp"

BombResult SequenceBombPolicy::roll() {
    // 本次 bomb 决策
    const bool bombed = (index_ < bombSeq_.size()) ? bombSeq_[index_] : false;

    // 本次使用的概率（用于输出解释）
    const double usedProb = (index_ < probSeq_.size()) ? probSeq_[index_] : defaultProb_;

    // 消耗一次 roll
    ++index_;

    // ✅ 更新“下一次 HUD 要显示的概率”
    currentProb_ = (index_ < probSeq_.size()) ? probSeq_[index_] : defaultProb_;

    return BombResult{ bombed, usedProb };
}

double SequenceBombPolicy::currentProb() const noexcept {
    return currentProb_;
}
