// Originally created by ooharayukio on 2015/09/16.

#pragma once

#include "BulletObject.h"
#include "UpgradeCard.h"

class PlayerObject : public HitObject
{
public:
    enum class Volley { None, Normal, Charged };

    ~PlayerObject() override;

    static PlayerObject* create();
    bool init() override;

    int getLife() const { return m_life; }
    void setLife(int life)
    {
        m_life = life;
        m_maxLife = life;
    }
    int getShieldCharges() const { return m_shieldCharges; }
    void setBasePower(int power) { m_basePower = power; }
    void setChargeMaxPower(int power) { m_chargeMaxPower = power; }
    void setChargeMaxTime(float duration) { m_chargeMaxTime = duration; }
    void setShotCycle(float cycle)
    {
        m_shotCycle = cycle;
        m_normalShotCycle = cycle;
    }
    void setShotSize(float scale) { m_shotSize = scale; }

    bool canApplyUpgrade(UpgradeCard card) const;
    void applyUpgrade(UpgradeCard card);
    Volley updateAction(float dt);
    void OnMashinGun() { m_mode = ShotMode::MachineGun; }
    void OnChage() { m_mode = ShotMode::ChargeShot; }
    bool isAlive() const { return m_life > 0; }

private:
    enum class State
    {
        Delay,
        Charge,
        Hit
    };

    enum class ShotMode
    {
        MachineGun,
        ChargeShot
    };

    BulletObject* createProjectile();
    Volley beginShot();
    Volley updateCharge(float dt);
    void cancelCharge();

    ax::RefPtr<BulletObject> m_chargeBullet;
    State m_state = State::Delay;
    ShotMode m_mode = ShotMode::MachineGun;
    int m_life = 1;
    int m_maxLife = 1;
    int m_basePower = 1;
    int m_chargeMaxPower = 1;
    int m_extraPiercing = 0;
    int m_debrisBurstRank = 0;
    int m_shieldCharges = 0;
    bool m_tripleShot = false;
    float m_chargeMaxTime = 1.5f;
    float m_shotCycle = 1.0f;
    float m_normalShotCycle = 1.0f;
    float m_shotSize = 1.0f;
    float m_shotDelay = 0.0f;
    float m_chargeTime = 0.0f;
    float m_hitTime = 0.0f;
};
