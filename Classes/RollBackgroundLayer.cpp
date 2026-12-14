// Originally created by ooharayukio on 2015/09/14.

#include "RollBackgroundLayer.h"

#include "GameData.h"

#include <cmath>

using namespace ax;

bool RollBackgroundLayer::init()
{
    if (!Layer::init())
    {
        return false;
    }

    const auto width = Director::getInstance()->getVisibleSize().width;
    for (auto& tile : _tiles)
    {
        tile = Sprite::create("game/way_boardwalk.png");
        if (!tile)
        {
            return false;
        }
        const auto size = tile->getContentSize();
        const auto scale = width / size.width;
        tile->setAnchorPoint(Vec2::ZERO);
        tile->setScale(scale);
        _tileHeight = size.height * scale;
        addChild(tile);
    }

    _offset = std::fmod(GameData::getInstance()->getGroundHeightMove(), _tileHeight);
    updatePosition();
    scheduleUpdate();
    return true;
}

void RollBackgroundLayer::update(float dt)
{
    _offset = std::fmod(_offset - _speed * dt, _tileHeight);
    GameData::getInstance()->setGroundHeightMove(_offset);
    updatePosition();
}

void RollBackgroundLayer::updatePosition()
{
    auto y = _offset;
    for (auto tile : _tiles)
    {
        tile->setPositionY(y);
        y += _tileHeight;
    }
}
