// Originally created by ooharayukio on 2015/09/16.

#pragma once

#include "HitObject.h"

class EnemyObject;

class BulletObject : public HitObject
{
public:
    static constexpr float ShotSpeed = 1800.0f;

    static BulletObject* create();
    bool init() override;

    int getAttack() const { return m_attack; }
    void setAttack(int attack) { m_attack = attack; }
    void setChargeScale(float scale) { m_chargeScale = scale; }
    void setRotateSpeed(float speed) { m_rotateSpeed = speed; }
    void setVelocity(ax::Vec2 velocity) { m_velocity = velocity; }
    void setExtraPiercing(int count) { m_extraPiercing = count; }
    void setDefeatBurstPower(int power) { m_defeatBurstPower = power; }

    bool tryHit(EnemyObject* enemy);
    void updateAction(float dt);
    void catchBody(ax::Node* target);
    void freeBody();
    void shot(bool playSound = true);

private:
    ax::Vector<HitObject*> m_hitEnemies;
    ax::Node* m_holder = nullptr;
    ax::Vec2 m_velocity{0.0f, ShotSpeed};
    int m_attack = 1;
    int m_extraPiercing = 0;
    int m_defeatBurstPower = 0;
    float m_chargeScale = 1.0f;
    float m_rotateSpeed = 5.0f * 360.0f;
};
