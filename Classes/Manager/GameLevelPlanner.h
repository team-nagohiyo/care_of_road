#pragma once

#include <cstddef>
#include <optional>

namespace GameLevelPlanner
{
enum class Phase { Intro, Pressure, Recovery };
enum class Lane { Left, Center, Right };
enum class EnemyKind { Box, Bag, Bin, Can, Fridge, Stone, Log, TV };

struct Hazard
{
    EnemyKind kind;
    Lane lane;
    int hitPoints;
};

struct Wave
{
    double at;
    Hazard first;
    std::optional<Hazard> second = std::nullopt;
};

constexpr float laneFraction(Lane lane)
{
    return static_cast<float>(lane) * 0.5f;
}

Phase phaseAt(double activeTime);
Wave waveAt(std::size_t index);
}
