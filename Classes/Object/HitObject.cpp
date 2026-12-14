// Originally created by ooharayukio on 2015/09/16.

#include "HitObject.h"

bool HitObject::initWithSprite(std::string_view texture)
{
    if (!Node::init())
    {
        return false;
    }

    m_sprite = ax::Sprite::create(texture);
    if (!m_sprite)
    {
        return false;
    }

    setContentSize(m_sprite->getContentSize());
    setAnchorPoint(ax::Vec2::ONE * 0.5f);
    m_sprite->setPosition(getContentSize() * 0.5f);
    addChild(m_sprite);
    return true;
}

void HitObject::entryHitObject(HitObject* object)
{
    m_hits.pushBack(object);
}
