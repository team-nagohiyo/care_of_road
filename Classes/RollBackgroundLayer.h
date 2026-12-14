// Originally created by ooharayukio on 2015/09/14.

#pragma once

#include "axmol.h"

#include <array>

class RollBackgroundLayer : public ax::Layer
{
public:
    CREATE_FUNC(RollBackgroundLayer);
    bool init() override;
    void update(float dt) override;

    float getSpeed() const { return _speed; }
    void setSpeed(float speed) { _speed = speed; }

private:
    void updatePosition();

    std::array<ax::Sprite*, 3> _tiles{};
    float _tileHeight = 0.0f;
    float _offset = 0.0f;
    float _speed = 200.0f;
};
