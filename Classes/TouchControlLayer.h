// Originally created by ooharayukio on 2015/09/16.

#pragma once

#include "axmol.h"

#include <functional>
#include <optional>
#include <utility>

class TouchControlLayer : public ax::Layer
{
public:
    enum class TapType { None, Normal, Charge };
    using TapCallback = std::function<void(ax::Vec2, TapType)>;

    CREATE_FUNC(TouchControlLayer);
    bool init() override;

    void setBeganCallback(TapCallback callback) { _began = std::move(callback); }
    void setMovedCallback(TapCallback callback) { _moved = std::move(callback); }
    void setEndedCallback(TapCallback callback) { _ended = std::move(callback); }

private:
    TapType getTapType(const ax::Vec2& position) const;
    void dispatch(ax::Touch* touch, const TapCallback& callback) const;

    TapCallback _began;
    TapCallback _moved;
    TapCallback _ended;
    std::optional<int> _activeTouch;
};
