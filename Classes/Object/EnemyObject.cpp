// Originally created by ooharayukio on 2015/09/16.

#include "EnemyObject.h"

#include "GameAudio.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace
{
constexpr std::array<std::string_view, 8> enemyTextures {
    "game/way/box.png",
    "game/way/bag.png",
    "game/way/bin.png",
    "game/way/can.png",
    "game/way/fridge.png",
    "game/way/stone.png",
    "game/way/log.png",
    "game/way/tv.png",
};
constexpr float hitDuration = 0.25f;
constexpr float burstDuration = 0.25f;
constexpr float collisionRadius = 44.0f;
}

EnemyObject* EnemyObject::create(int characterId)
{
    return ax::utils::createInstance<EnemyObject>(&EnemyObject::init, characterId);
}

bool EnemyObject::init(int characterId)
{
    const auto index = static_cast<std::size_t>(characterId);
    if (!initWithSprite(enemyTextures[index < enemyTextures.size() ? index : 0]))
    {
        return false;
    }

    setHitLength(collisionRadius);
    m_warningRing = ax::DrawNode::create();
    if (!m_warningRing)
    {
        return false;
    }
    const auto center = getContentSize() * 0.5f;
    m_warningRing->drawCircle(center, 57.0f, 0.0f, 40, false, ax::Color4F(0.28f, 0.12f, 0.05f, 0.95f), 7.0f);
    m_warningRing->drawCircle(center, 57.0f, 0.0f, 40, false, ax::Color4F(1.0f, 0.84f, 0.35f, 1.0f), 3.0f);
    m_warningRing->setVisible(false);
    addChild(m_warningRing, -1);
    return true;
}

bool EnemyObject::queueShotDamage(int damage, int burstPower)
{
    if (!isUnlockOfDamage() || !getEnabled() || damage <= 0 || m_pendingDamage >= m_life)
    {
        return false;
    }

    m_pendingDamage += std::min(damage, m_life - m_pendingDamage);
    if (m_pendingDamage == m_life)
    {
        m_pendingBurstPower = burstPower;
    }
    return true;
}

bool EnemyObject::applyBurstDamage(int power)
{
    if (!isAlive() || !getEnabled() || power <= 0)
    {
        return false;
    }

    applyDamage(power, power);
    return !isAlive();
}

void EnemyObject::applyDamage(int damage, int burstPower)
{
    const int appliedDamage = std::min(damage, m_life);
    m_life -= appliedDamage;
    const float impact = static_cast<float>(std::log1p(appliedDamage));
    if (m_life == 0)
    {
        m_defeatBurstPower = burstPower;
        m_defeatScale = 1.25f + 0.23f * std::min(3.0f, impact);
        setEnabled(false);
        m_warningRing->setVisible(false);
        m_state = EnemyState::DEAD;
        GameAudio::playEffect("sound/se_burst.mp3");
    }
    else
    {
        m_state = EnemyState::HIT;
        m_hitDelay = 0.0f;
        const auto tint = static_cast<std::uint8_t>(255.0f * (1.0f - std::min(1.0f, 0.55f * impact)));
        m_sprite->setColor(ax::Color3B(255, tint, tint));
        GameAudio::playEffect("sound/se_enemy_hit.mp3");
    }
}

bool EnemyObject::updateWarning(bool nearPlayerArea, float dt)
{
    const auto show = isAlive() && nearPlayerArea;
    const auto wasVisible = m_warningRing->isVisible();
    if (show && wasVisible)
    {
        m_warningTime += dt;
    }
    m_warningRing->setVisible(show);
    return show && !wasVisible;
}

void EnemyObject::updateAction(float dt)
{
    if (m_pendingDamage > 0)
    {
        if (isAlive())
        {
            applyDamage(m_pendingDamage, m_pendingBurstPower);
        }
        m_pendingDamage = 0;
        m_pendingBurstPower = 0;
    }

    if (m_state == EnemyState::HIT)
    {
        m_hitDelay += dt;
        if (m_hitDelay >= hitDuration)
        {
            m_hitDelay = 0.0f;
            m_sprite->setColor(ax::Color3B::WHITE);
            m_state = EnemyState::WAIT;
        }
    }
    else if (m_state == EnemyState::DEAD)
    {
        m_defeatTime += dt;
        const float progress = std::min(1.0f, m_defeatTime / burstDuration);
        m_sprite->setScale(1.0f + (m_defeatScale - 1.0f) * progress);
        m_sprite->setOpacity(static_cast<std::uint8_t>(255.0f * (1.0f - progress)));
        if (progress >= 1.0f)
        {
            m_state = EnemyState::SOUL;
        }
    }
}
