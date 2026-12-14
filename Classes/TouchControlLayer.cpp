// Originally created by ooharayukio on 2015/09/16.

#include "TouchControlLayer.h"

#include "GameTypography.h"

using namespace ax;

namespace
{
constexpr float AreaHeight = 125.0f;
constexpr float BadgeHeight = 34.0f;
constexpr float BadgeX = 14.0f;
constexpr float BadgeCenterY = 35.0f;

LayerColor* createArea(float width, const Color4B& wash, const Color4B& badge, const char* text)
{
    auto* area = LayerColor::create(wash, width, AreaHeight);
    auto* accents = DrawNode::create();
    auto* label = GameTypography::label(text, 23.0f, GameTypography::Cream);
    if (!area || !accents || !label)
    {
        return nullptr;
    }

    accents->setBlendFunc(BlendFunc::ALPHA_NON_PREMULTIPLIED);
    accents->properties.setFactor(1.0f);
    Color4F divider{badge};
    divider.a = 0.34f;
    accents->drawSolidRect(Vec2{0.0f, AreaHeight - 2.0f}, Vec2{width, AreaHeight}, divider);

    const float badgeRadius = BadgeHeight * 0.5f;
    const float badgeWidth = label->getContentSize().width + 28.0f;
    const Vec2 left{BadgeX + badgeRadius, BadgeCenterY};
    const Vec2 right{BadgeX + badgeWidth - badgeRadius, BadgeCenterY};
    accents->drawSegment(left, right, BadgeHeight, Color4F(badge));
    area->addChild(accents);

    label->setPosition(BadgeX + badgeWidth * 0.5f, BadgeCenterY);
    area->addChild(label, 1);
    return area;
}
}

bool TouchControlLayer::init()
{
    if (!Layer::init())
    {
        return false;
    }

    const auto width = Director::getInstance()->getVisibleSize().width;
    setContentSize(Size(width, 2.0f * AreaHeight));

    auto normal = createArea(width, Color4B(54, 139, 92, 30), Color4B(36, 88, 60, 226), "Normal Area");
    auto charge = createArea(width, Color4B(228, 164, 60, 34), Color4B(125, 73, 27, 230), "Charge Area");
    if (!normal || !charge)
    {
        return false;
    }

    normal->setPositionY(AreaHeight);
    addChild(normal);
    addChild(charge);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* touch, Event*) {
        if (_activeTouch)
        {
            return false;
        }
        _activeTouch = touch->getID();
        dispatch(touch, _began);
        return true;
    };
    listener->onTouchMoved = [this](Touch* touch, Event*) {
        if (_activeTouch == touch->getID())
        {
            dispatch(touch, _moved);
        }
    };
    listener->onTouchEnded = [this](Touch* touch, Event*) {
        if (_activeTouch == touch->getID())
        {
            _activeTouch.reset();
            dispatch(touch, _ended);
        }
    };
    listener->onTouchCancelled = [this](Touch* touch, Event*) {
        if (_activeTouch == touch->getID())
        {
            _activeTouch.reset();
            if (_moved)
            {
                _moved(convertToNodeSpace(touch->getLocation()), TapType::None);
            }
        }
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    return true;
}

TouchControlLayer::TapType TouchControlLayer::getTapType(const Vec2& position) const
{
    if (!Rect(Vec2::ZERO, getContentSize()).containsPoint(position))
    {
        return TapType::None;
    }
    return position.y >= AreaHeight ? TapType::Normal : TapType::Charge;
}

void TouchControlLayer::dispatch(Touch* touch, const TapCallback& callback) const
{
    if (callback)
    {
        const auto position = convertToNodeSpace(touch->getLocation());
        callback(position, getTapType(position));
    }
}
