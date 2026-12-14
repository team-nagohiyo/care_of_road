// Originally created by ooharayukio on 2015/09/16.

#pragma once

#include "HitObject.h"

class EnemyObject : public HitObject
{
public:
    enum class EnemyState
    {
        WAIT,
        HIT,
        DEAD,
        SOUL
    };

    static EnemyObject* create(int characterId);
    bool init(int characterId);

    int getScore() const { return m_score; }
    void setScore(int score) { m_score = score; }
    int getLife() const { return m_life; }
    void setLife(int life) { m_life = life; }
    int getMaxLife() const { return m_maxLife; }
    void setMaxLife(int life) { m_maxLife = life; }
    EnemyState getState() const { return m_state; }

    bool queueShotDamage(int damage, int burstPower);
    bool applyBurstDamage(int power);
    bool shouldBurstOnDefeat() const { return !isAlive() && m_defeatBurstPower > 0; }
    int getDefeatBurstPower() const { return m_defeatBurstPower; }

    void updateAction(float dt);
    bool updateWarning(bool nearPlayerArea, float dt);
    float getWarningTime() const { return m_warningTime; }
    bool isUnlockOfDamage() const { return m_state == EnemyState::WAIT; }
    bool isAlive() const { return m_life > 0; }

private:
    void applyDamage(int damage, int burstPower);

    int m_score = 100;
    int m_life = 1;
    int m_maxLife = 1;
    int m_pendingDamage = 0;
    int m_pendingBurstPower = 0;
    int m_defeatBurstPower = 0;
    EnemyState m_state = EnemyState::WAIT;
    float m_hitDelay = 0.0f;
    float m_defeatTime = 0.0f;
    float m_defeatScale = 1.0f;
    float m_warningTime = 0.0f;
    ax::DrawNode* m_warningRing = nullptr;
};
