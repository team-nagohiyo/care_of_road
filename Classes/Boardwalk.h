#pragma once

#include <algorithm>

namespace Boardwalk
{
// The playable deck occupies this horizontal portion of the road texture.
inline constexpr float LeftEdge = 0.18f;
inline constexpr float RightEdge = 0.82f;

struct HorizontalBounds
{
    float left;
    float right;
};

constexpr HorizontalBounds centerBounds(float contentWidth, float halfExtent)
{
    const float center = contentWidth * (LeftEdge + RightEdge) * 0.5f;
    const float halfDeck = contentWidth * (RightEdge - LeftEdge) * 0.5f;
    const float halfSpan = std::max(0.0f, halfDeck - halfExtent);
    return {center - halfSpan, center + halfSpan};
}
}
