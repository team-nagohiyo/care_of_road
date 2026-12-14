// Originally created by ooharayukio on 2015/09/16.

#include "BulletObject.h"

#include "EnemyObject.h"
#include "GameAudio.h"

#include <algorithm>
#include <cmath>

namespace
{
const ax::Vec2 heldPositionOffset(0.0f, 50.0f);
}

BulletObject* BulletObject::create()
{
    return ax::utils::createInstance<BulletObject>();
}

bool BulletObject::init()
{
    return initWithSprite("game/way/ball.png");
}

bool BulletObject::tryHit(EnemyObject* enemy)
{
    if (!getEnabled() || m_attack <= 0 || !enemy || m_hitEnemies.contains(enemy) ||
        !enemy->queueShotDamage(m_attack, m_defeatBurstPower))
    {
        return false;
    }

    m_hitEnemies.pushBack(enemy);

    const int cost = std::max(1, enemy->getMaxLife());
    if (m_attack > cost)
    {
        m_attack -= cost;
    }
    else if (m_extraPiercing > 0)
    {
        // An added target gets the projectile's remaining damage at normal exhaustion.
        --m_extraPiercing;
    }
    else
    {
        m_attack = 0;
        setEnabled(false);
    }
    return true;
}

void BulletObject::updateAction(float dt)
{
    if (m_holder)
    {
        setPosition(m_holder->getPosition() + heldPositionOffset);
    }
    else
    {
        setPosition(getPosition() + m_velocity * dt);
    }

    m_sprite->setRotation(std::fmod(m_sprite->getRotation() + m_rotateSpeed * dt, 360.0f));
    m_sprite->setScaleY(std::max(0.5f, m_chargeScale));
}

void BulletObject::catchBody(ax::Node* target)
{
    m_holder = target;
    setPosition(target->getPosition() + heldPositionOffset);
    setEnabled(false);
}

void BulletObject::freeBody()
{
    m_holder = nullptr;
    setEnabled(true);
}

void BulletObject::shot(bool playSound)
{
    if (m_holder)
    {
        setPosition(m_holder->getPosition() + heldPositionOffset);
    }
    freeBody();
    if (playSound)
    {
        GameAudio::playEffect("sound/se_shot.mp3");
    }
}
