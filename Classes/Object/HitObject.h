// Originally created by ooharayukio on 2015/09/16.

#pragma once

#include "axmol.h"

class HitObject : public ax::Node
{
public:
    bool getEnabled() const { return m_enabled; }
    void setEnabled(bool enabled) { m_enabled = enabled; }
    float getHitLength() const { return m_hitLength; }
    void setHitLength(float length) { m_hitLength = length; }

    void entryHitObject(HitObject* object);
    ax::Vector<HitObject*>& getHitObjectList() { return m_hits; }

protected:
    bool initWithSprite(std::string_view texture);

    ax::Sprite* m_sprite = nullptr;

private:
    ax::Vector<HitObject*> m_hits;
    bool m_enabled = true;
    float m_hitLength = 64.0f;
};
