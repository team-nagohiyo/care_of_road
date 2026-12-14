// Originally created by 大原幸夫 on 2015/09/16.

#pragma once

#include "axmol.h"
#include "BulletObject.h"
#include "EnemyObject.h"
#include "TouchControlLayer.h"
#include "UpgradeCard.h"

#include <cstdint>
#include <vector>

class PlayerObject;
class RollBackgroundLayer;
class UpgradeChoiceLayer;

class GameScene : public ax::Layer
{
public:
    static ax::Scene* createScene();
    CREATE_FUNC(GameScene);

    bool init() override;
    void onEnter() override;
    void onExit() override;
    void update(float dt) override;

    void entryEnemyObject(EnemyObject* enemy);
    void entryBulletObject(BulletObject* bullet);

private:
    enum class State { StartWait, Starting, Playing, ChoosingUpgrade, GameOverWait, Finished };

    struct CoinDrop
    {
        ax::Sprite* node;
        int amount;
        float baseScale;
        float pickupTime = -1.0f;
    };

    bool createHud();
    void updateHud();
    float checkCollisions();
    void updatePlay(float dt);
    void collectDefeats();
    void dropCoins(ax::Vec2 position, int amount);
    void updateCoins(float dt);
    void offerUpgrade();
    void applyCard(UpgradeCard card);
    void removeFinishedObjects();
    void movePlayer(ax::Vec2 position, TouchControlLayer::TapType type);
    void endTouch(ax::Vec2 position, TouchControlLayer::TapType type);

    ax::Vector<EnemyObject*> _enemies;
    ax::Vector<BulletObject*> _bullets;
    std::vector<CoinDrop> _coins;
    ax::Node* _enemyLayer = nullptr;
    ax::Node* _bulletLayer = nullptr;
    RollBackgroundLayer* _background = nullptr;
    PlayerObject* _player = nullptr;
    TouchControlLayer* _controls = nullptr;
    ax::Label* _scoreLabel = nullptr;
    ax::Label* _lifeLabel = nullptr;
    ax::Label* _coinLabel = nullptr;
    ax::Label* _shieldLabel = nullptr;
    ax::Label* _tapStart = nullptr;
    UpgradeChoiceLayer* _upgradeChoice = nullptr;
    int _shownScore = -1;
    int _shownLife = -1;
    int _shownCoins = -1;
    int _shownShieldCharges = -1;
    int _magnetLevel = 0;
    std::int64_t _nextUpgradeAt = 3;
    std::int64_t _upgradeInterval = 5;
    State _state = State::StartWait;
    float _stateTime = 0.0f;
};
