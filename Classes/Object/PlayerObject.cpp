// Originally created by ooharayukio on 2015/09/16.

#include "PlayerObject.h"

#include "GameAudio.h"
#include "GameMediator.h"

#include <algorithm>
#include <limits>

namespace
{
constexpr float minimumShotCycle = 0.05f;
constexpr float minimumChargeTime = 0.10f;
constexpr float speedUpgradeFactor = 0.8f;
constexpr float spreadRatio = 0.23f;
constexpr float collisionRadius = 44.0f;
}

PlayerObject::~PlayerObject()
{
    cancelCharge();
}

PlayerObject* PlayerObject::create()
{
    return ax::utils::createInstance<PlayerObject>();
}

bool PlayerObject::init()
{
    setHitLength(collisionRadius);
    return initWithSprite("game/way/turtle.png");
}

bool PlayerObject::canApplyUpgrade(UpgradeCard card) const
{
    constexpr int maxRank = std::numeric_limits<int>::max();
    switch (card)
    {
        case UpgradeCard::TripleShot:
            return !m_tripleShot;
        case UpgradeCard::Piercing:
            return m_extraPiercing < maxRank;
        case UpgradeCard::QuickCharge:
            return m_chargeMaxTime > minimumChargeTime;
        case UpgradeCard::DebrisBurst:
            return m_debrisBurstRank < maxRank;
        case UpgradeCard::CoinMagnet:
            return true;
        case UpgradeCard::ShellGuard:
            return m_shieldCharges < maxRank;
        case UpgradeCard::RapidFire:
            return m_normalShotCycle > minimumShotCycle;
        case UpgradeCard::Repair:
            return m_life < m_maxLife;
    }
    return false;
}

void PlayerObject::applyUpgrade(UpgradeCard card)
{
    if (!canApplyUpgrade(card))
    {
        return;
    }

    switch (card)
    {
        case UpgradeCard::TripleShot:
            m_tripleShot = true;
            break;
        case UpgradeCard::Piercing:
            ++m_extraPiercing;
            break;
        case UpgradeCard::QuickCharge:
            m_chargeMaxTime = std::max(minimumChargeTime, m_chargeMaxTime * speedUpgradeFactor);
            break;
        case UpgradeCard::DebrisBurst:
            ++m_debrisBurstRank;
            break;
        case UpgradeCard::CoinMagnet:
            break;
        case UpgradeCard::ShellGuard:
            ++m_shieldCharges;
            break;
        case UpgradeCard::RapidFire:
            m_normalShotCycle = std::max(minimumShotCycle, m_normalShotCycle * speedUpgradeFactor);
            break;
        case UpgradeCard::Repair:
            ++m_life;
            break;
    }
}

PlayerObject::Volley PlayerObject::updateAction(float dt)
{
    if (m_state != State::Hit && !getHitObjectList().empty())
    {
        cancelCharge();
        if (m_shieldCharges > 0)
        {
            --m_shieldCharges;
            m_sprite->setColor(ax::Color3B(100, 180, 255));
        }
        else
        {
            --m_life;
            m_sprite->setColor(ax::Color3B::RED);
        }
        m_state = State::Hit;
        m_hitTime = 0.0f;
        GameAudio::playEffect("sound/se_enemy_hit.mp3");
    }
    getHitObjectList().clear();

    switch (m_state)
    {
        case State::Delay:
            m_shotDelay -= dt;
            if (m_shotDelay <= 0.0f)
            {
                return beginShot();
            }
            break;
        case State::Charge:
            return updateCharge(dt);
        case State::Hit:
            m_hitTime += dt;
            if (m_hitTime >= 0.5f)
            {
                m_sprite->setColor(ax::Color3B::WHITE);
                m_state = State::Delay;
            }
            break;
    }
    return Volley::None;
}

BulletObject* PlayerObject::createProjectile()
{
    auto* bullet = BulletObject::create();
    if (!bullet)
    {
        return nullptr;
    }

    bullet->setPosition(getPosition());
    bullet->setAttack(m_basePower);
    bullet->setScale(m_shotSize);
    bullet->setHitLength(bullet->getHitLength() * m_shotSize);
    bullet->setExtraPiercing(m_extraPiercing);
    GameMediator::getInstance()->entryBulletObjectToField(bullet);
    return bullet;
}

PlayerObject::Volley PlayerObject::beginShot()
{
    const bool charged = m_mode == ShotMode::ChargeShot;
    m_shotDelay = std::max(minimumShotCycle, charged ? m_shotCycle : m_normalShotCycle);
    auto* bullet = createProjectile();
    if (!bullet)
    {
        return Volley::None;
    }

    if (charged)
    {
        m_chargeTime = 0.0f;
        m_chargeBullet = bullet;
        bullet->setRotateSpeed(0.0f);
        bullet->catchBody(this);
        m_state = State::Charge;
        return Volley::None;
    }

    bullet->shot();
    if (m_tripleShot)
    {
        for (float horizontal : {-spreadRatio, spreadRatio})
        {
            if (auto* spread = createProjectile())
            {
                const auto direction = ax::Vec2(horizontal, 1.0f).getNormalized();
                spread->setVelocity(direction * BulletObject::ShotSpeed);
                spread->shot(false);
            }
        }
    }
    return Volley::Normal;
}

PlayerObject::Volley PlayerObject::updateCharge(float dt)
{
    const float maximumTime = std::max(minimumChargeTime, m_chargeMaxTime);
    const float rate = std::min(1.0f, m_chargeTime / maximumTime);
    m_chargeBullet->setChargeScale(1.0f + rate);
    m_chargeBullet->setRotateSpeed(15.0f * 360.0f * rate);

    if (m_mode == ShotMode::MachineGun || rate >= 1.0f)
    {
        const int attack = m_basePower + static_cast<int>(m_chargeMaxPower * rate);
        m_chargeBullet->setAttack(attack);
        m_chargeBullet->setExtraPiercing(m_extraPiercing);
        if (m_debrisBurstRank > 0)
        {
            const int additionalPower = std::min(m_debrisBurstRank - 1, std::numeric_limits<int>::max() - attack);
            m_chargeBullet->setDefeatBurstPower(attack + additionalPower);
        }
        m_chargeBullet->shot();
        m_chargeBullet.reset();
        m_state = State::Delay;
        return Volley::Charged;
    }
    m_chargeTime += dt;
    return Volley::None;
}

void PlayerObject::cancelCharge()
{
    if (m_chargeBullet)
    {
        m_chargeBullet->freeBody();
        m_chargeBullet->setAttack(0);
        m_chargeBullet.reset();
    }
}
