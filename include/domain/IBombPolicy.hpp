#pragma once

struct BombResult { bool bombed; double probUsed; };

struct IBombPolicy {
    virtual ~IBombPolicy() = default;
    virtual BombResult roll() = 0;    // consume once & refresh internal prob
    virtual double currentProb() const noexcept = 0;
};


// struct BombResult { bool bombed; double probUsed; };

// struct IBombPolicy {
//     virtual ~IBombPolicy() = default;
//     virtual BombResult roll() = 0;    // consume once & refresh internal prob
//     virtual double currentProb() const noexcept = 0;
// };
