#include "GameLevelPlanner.h"

#include <cmath>
#include <iterator>

namespace GameLevelPlanner
{
namespace
{
using enum EnemyKind;
using enum Lane;

// Times are seconds after the entrance animation, without time spent choosing cards.
constexpr Wave opening[] = {
    // 0–10 seconds: time to aim, collect and try a charge shot on the bin.
    {0.4, {Bag, Center, 1}},
    {1.9, {Box, Left, 1}},
    {3.4, {Bag, Right, 1}},
    {6.0, {Bin, Center, 2}},
    {7.7, {Box, Left, 1}},
    {9.0, {Bag, Right, 1}},

    // 10–20 seconds: introduce pairs and vary which lane stays open.
    {10.4, {Box, Left, 1}, Hazard{Bag, Right, 1}},
    {11.9, {Bin, Center, 2}},
    {13.4, {Bag, Center, 1}, Hazard{Can, Right, 2}},
    {15.1, {Bin, Left, 2}},
    {16.5, {Box, Left, 1}, Hazard{Bag, Right, 1}},
    {18.4, {Box, Center, 1}, Hazard{Can, Right, 2}},

    // 20–30 seconds: single targets with time to follow their coins.
    {20.8, {Bag, Center, 1}},
    {23.4, {Box, Left, 1}},
    {26.0, {Bin, Right, 2}},
    {28.5, {Bag, Center, 1}},

    // 30–40 seconds: tougher targets and another change of safe lanes.
    {30.4, {Bin, Center, 2}, Hazard{Bag, Right, 1}},
    {31.8, {Can, Left, 2}},
    {33.2, {Stone, Left, 3}, Hazard{Box, Right, 1}},
    {34.8, {Bag, Center, 1}},
    {36.3, {Box, Left, 1}, Hazard{Can, Center, 2}},
    {38.2, {TV, Right, 3}},
};

constexpr double repeatStart = 40.0;
constexpr double repeatDuration = 20.0;
constexpr Wave repeat[] = {
    // First half: recovery singles.
    {0.8, {Bag, Left, 1}},
    {3.4, {Stone, Right, 3}},
    {6.0, {Box, Center, 1}},
    {8.5, {TV, Right, 3}},

    // Second half: short pressure patterns with at most two targets per row.
    {10.4, {Bin, Left, 2}, Hazard{Box, Center, 1}},
    {11.8, {Log, Right, 3}},
    {13.2, {Bag, Left, 1}, Hazard{Can, Right, 2}},
    {14.6, {Fridge, Center, 4}},
    {16.0, {TV, Left, 3}, Hazard{Box, Center, 1}},
    {17.4, {Bag, Left, 1}, Hazard{Stone, Right, 3}},
    {18.8, {Bag, Center, 1}},
};
}

Phase phaseAt(double activeTime)
{
    if (activeTime < 10.0)
    {
        return Phase::Intro;
    }
    return std::fmod(activeTime, repeatDuration) < 10.0 ? Phase::Recovery : Phase::Pressure;
}

Wave waveAt(std::size_t index)
{
    if (index < std::size(opening))
    {
        return opening[index];
    }

    index -= std::size(opening);
    const auto cycle = index / std::size(repeat);
    auto wave = repeat[index % std::size(repeat)];
    wave.at += repeatStart + repeatDuration * static_cast<double>(cycle);
    return wave;
}
}
