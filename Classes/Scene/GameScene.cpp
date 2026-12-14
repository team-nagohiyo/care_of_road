// Originally created by 大原幸夫 on 2015/09/16.

#include "GameScene.h"

#include "Boardwalk.h"
#include "EnemyGenerator.h"
#include "GameAudio.h"
#include "GameData.h"
#include "GameMediator.h"
#include "GameOverScene.h"
#include "GameTypography.h"
#include "PlayerObject.h"
#include "RollBackgroundLayer.h"
#include "UpgradeChoiceLayer.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>
#include <string_view>

using namespace ax;

namespace
{
constexpr float StartOffscreenY = -128.0f;
constexpr float StartPlayY = 200.0f;
constexpr float EntranceTime = 1.5f;
constexpr float GameOverDelay = 0.5f;
constexpr float MaxFrameStep = 0.05f;
constexpr float HudMargin = 10.0f;
constexpr float CoinSize = 32.0f;
constexpr float CoinDespawnY = -14.0f;
constexpr float CoinPickupTime = 0.18f;
constexpr float CoinCatchRadius = 55.0f;
constexpr float CoinPullSpeed = 480.0f;
constexpr int MaxMagnetLevel = 4;
constexpr float BurstRadius = 115.0f;
constexpr float WarningLeadTime = 0.70f;

void traceLevel(const char* event, double value = 0.0)
{
    static const bool enabled = [] {
        const auto* option = std::getenv("CARE_OF_WAY_LEVEL_TRACE");
        return option && std::string_view(option) == "1";
    }();
    if (enabled)
    {
        const auto time = EnemyGenerator::getInstance()->getElapsedPlayTime();
        std::fprintf(stderr, "[level] %.3f %s %.3f\n", time, event, value);
    }
}

bool overlaps(const HitObject* first, const HitObject* second)
{
    const auto radius = first->getHitLength() + second->getHitLength();
    return first->getPosition().distanceSquared(second->getPosition()) < radius * radius;
}
}

Scene* GameScene::createScene()
{
    auto layer = GameScene::create();
    if (!layer)
    {
        return nullptr;
    }

    auto scene = Scene::create();
    scene->addChild(layer);
    return scene;
}

bool GameScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    auto director = Director::getInstance();
    const auto size = director->getVisibleSize();
    setContentSize(size);
    setPosition(director->getVisibleOrigin());

    _background = RollBackgroundLayer::create();
    _enemyLayer = Node::create();
    _bulletLayer = Node::create();
    _player = PlayerObject::create();
    _controls = TouchControlLayer::create();
    _tapStart = GameTypography::label("Tap Start", 46.0f, GameTypography::Cream);
    if (!_background || !_enemyLayer || !_bulletLayer || !_player || !_controls || !_tapStart || !createHud())
    {
        return false;
    }

    addChild(_background);
    addChild(_enemyLayer, 10);
    addChild(_bulletLayer, 20);
    addChild(_player, 30);
    addChild(_controls, 1);
    addChild(_tapStart, 100);
    _tapStart->enableOutline(GameTypography::Ink, 3.0f);
    _tapStart->setPosition(size * 0.5f);
    _player->setPosition(size.width * 0.5f, StartOffscreenY);

    auto data = GameData::getInstance();
    data->loadSettingData();
    data->beginRun();
    _player->setBasePower(data->getBasePower());
    _player->setShotCycle(data->getShotCycle());
    _player->setShotSize(data->getShotSize());
    _player->setChargeMaxPower(data->getChargePower());
    _player->setChargeMaxTime(data->getChargeTime());
    _player->setLife(std::max(1, data->getPlayerHp()));
    _player->OnMashinGun();
    updateHud();

    auto generator = EnemyGenerator::getInstance();
    generator->reset();
    generator->setSpawnArea(size.width, size.height + 64.0f);

    auto move = [this](Vec2 position, TouchControlLayer::TapType type) { movePlayer(position, type); };
    _controls->setBeganCallback(move);
    _controls->setMovedCallback(move);
    _controls->setEndedCallback(
        [this](Vec2 position, TouchControlLayer::TapType type) { endTouch(position, type); });
    scheduleUpdate();
    return true;
}

void GameScene::onEnter()
{
    Layer::onEnter();
    GameMediator::getInstance()->setMediateGameScene(this);
}

void GameScene::onExit()
{
    GameMediator::getInstance()->clearMediateGameScene(this);
    Layer::onExit();
}

bool GameScene::createHud()
{
    _scoreLabel = GameTypography::label("Score 000000000000", 30.0f, GameTypography::Cream);
    _lifeLabel = GameTypography::label("Player Life 1", 28.0f, GameTypography::Cream);
    _coinLabel = GameTypography::label("Coins 0   Next 3", 28.0f, Color4B{255, 228, 143, 255});
    _shieldLabel = GameTypography::label("Guard x0", 24.0f, Color4B{205, 240, 255, 255});
    if (!_scoreLabel || !_lifeLabel || !_coinLabel || !_shieldLabel)
    {
        return false;
    }

    for (auto label : {_scoreLabel, _lifeLabel, _coinLabel, _shieldLabel})
    {
        label->enableOutline(GameTypography::Ink, 2.0f);
        addChild(label, 50);
    }

    const auto size = getContentSize();
    const auto top = size.height - HudMargin;
    const auto lifeTop = top - std::max(44.0f, _scoreLabel->getContentSize().height) - HudMargin;
    _scoreLabel->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    _scoreLabel->setPosition(HudMargin, top);

    _lifeLabel->setAnchorPoint(Vec2::ANCHOR_TOP_RIGHT);
    _lifeLabel->setPosition(size.width - HudMargin, lifeTop);

    _coinLabel->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    _coinLabel->setPosition(HudMargin, lifeTop);

    _shieldLabel->setAnchorPoint(Vec2::ANCHOR_TOP_RIGHT);
    _shieldLabel->setPosition(size.width - HudMargin, lifeTop - _lifeLabel->getContentSize().height - 4.0f);
    return true;
}

void GameScene::updateHud()
{
    const auto score = GameData::getInstance()->getGameScore();
    if (_shownScore != score)
    {
        char display[24];
        std::snprintf(display, sizeof(display), "Score %012d", score);
        _scoreLabel->setString(display);
        _shownScore = score;
    }

    const auto life = std::max(0, _player->getLife());
    if (_shownLife != life)
    {
        _lifeLabel->setString("Player Life " + std::to_string(life));
        _shownLife = life;
    }

    const auto coins = GameData::getInstance()->getRunCoins();
    if (_shownCoins != coins)
    {
        _coinLabel->setString("Coins " + std::to_string(coins) + "   Next " + std::to_string(_nextUpgradeAt));
        _shownCoins = coins;
    }

    const auto shields = _player->getShieldCharges();
    if (_shownShieldCharges != shields)
    {
        _shieldLabel->setString("Guard x" + std::to_string(shields));
        _shieldLabel->setVisible(shields > 0);
        _shownShieldCharges = shields;
    }
}

void GameScene::update(float dt)
{
    if (_state == State::ChoosingUpgrade)
    {
        return;
    }
    dt = std::min(dt, MaxFrameStep);
    _stateTime += dt;

    switch (_state)
    {
        case State::Starting:
        {
            const auto progress = std::min(_stateTime / EntranceTime, 1.0f);
            _player->setPositionY(StartOffscreenY + progress * (StartPlayY - StartOffscreenY));
            if (progress == 1.0f)
            {
                _state = State::Playing;
                traceLevel("start");
            }
            break;
        }
        case State::Playing:
            updatePlay(dt);
            break;
        case State::GameOverWait:
            if (_stateTime >= GameOverDelay)
            {
                _state = State::Finished;
                if (auto scene = GameOverScene::createScene())
                {
                    Director::getInstance()->replaceScene(scene);
                }
            }
            break;
        default:
            break;
    }
}

float GameScene::checkCollisions()
{
    float shortestWarning = std::numeric_limits<float>::infinity();
    for (auto enemy : _enemies)
    {
        if (!enemy->getEnabled())
        {
            continue;
        }

        if (enemy->isUnlockOfDamage())
        {
            for (auto bullet : _bullets)
            {
                if (bullet->getEnabled() && overlaps(bullet, enemy))
                {
                    bullet->tryHit(enemy);
                }
            }
        }

        if (_player->getEnabled() && overlaps(_player, enemy))
        {
            _player->entryHitObject(enemy);
            shortestWarning = std::min(shortestWarning, enemy->getWarningTime());
        }
    }
    return shortestWarning;
}

void GameScene::updatePlay(float dt)
{
    EnemyGenerator::getInstance()->updateSchedule(dt);
    const float contactWarning = checkCollisions();

    const auto speed = _background->getSpeed();
    const auto warningStart = _controls->getContentSize().height + _player->getHitLength() + speed * WarningLeadTime;
    for (auto enemy : _enemies)
    {
        enemy->setPositionY(enemy->getPositionY() - speed * dt);
        enemy->updateAction(dt);
        if (enemy->updateWarning(enemy->getPositionY() <= warningStart + enemy->getHitLength(), dt))
        {
            traceLevel("warn", enemy->getPositionX());
        }
    }
    collectDefeats();

    for (auto bullet : _bullets)
    {
        bullet->updateAction(dt);
    }
    const auto life = _player->getLife();
    const auto shields = _player->getShieldCharges();
    const auto volley = _player->updateAction(dt);
    if (volley != PlayerObject::Volley::None)
    {
        traceLevel(volley == PlayerObject::Volley::Normal ? "normal" : "charge", 1.0);
    }
    if (_player->getLife() < life)
    {
        traceLevel("hit", contactWarning);
    }
    if (_player->getShieldCharges() < shields)
    {
        traceLevel("guard", contactWarning);
    }
    removeFinishedObjects();

    if (!_player->isAlive())
    {
        traceLevel("finish", GameData::getInstance()->getRunCoins());
        _state = State::GameOverWait;
        _stateTime = 0.0f;
    }
    else
    {
        updateCoins(dt);
        offerUpgrade();
    }
    updateHud();
}

void GameScene::collectDefeats()
{
    auto data = GameData::getInstance();
    std::vector<EnemyObject*> defeated;
    for (auto enemy : _enemies)
    {
        if (!enemy->isAlive() && enemy->getScore() > 0)
        {
            defeated.push_back(enemy);
        }
    }

    for (std::size_t index = 0; index < defeated.size(); ++index)
    {
        auto enemy = defeated[index];
        const int reward = enemy->getScore();
        const int score = data->getGameScore();
        data->setGameScore(score + std::min(reward, std::numeric_limits<int>::max() - score));
        enemy->setScore(0);
        dropCoins(enemy->getPosition(), std::clamp(reward / 100, 1, 5));
        traceLevel("defeat", 1.0);

        if (enemy->shouldBurstOnDefeat())
        {
            const auto center = enemy->getPosition();
            const int power = enemy->getDefeatBurstPower();
            auto burst = DrawNode::create();
            if (burst)
            {
                burst->drawCircle(Vec2::ZERO, BurstRadius, 0.0f, 32, false, Color4F(1.0f, 0.75f, 0.25f, 0.9f));
                burst->setPosition(center);
                addChild(burst, 35);
                burst->runAction(Sequence::create(DelayTime::create(0.20f), RemoveSelf::create(), nullptr));
            }

            for (auto nearby : _enemies)
            {
                if (nearby->isAlive() && nearby->getPosition().distanceSquared(center) < BurstRadius * BurstRadius &&
                    nearby->applyBurstDamage(power))
                {
                    defeated.push_back(nearby);
                }
            }
        }
    }
}

void GameScene::dropCoins(Vec2 position, int amount)
{
    auto coin = Sprite::create("game/way_coin.png");
    if (!coin)
    {
        return;
    }

    const auto size = coin->getContentSize();
    const auto scale = CoinSize / std::max(size.width, size.height);
    coin->setScale(scale);
    coin->setPosition(position);
    addChild(coin, 25);
    _coins.push_back({coin, amount, scale});
}

void GameScene::updateCoins(float dt)
{
    const auto playerPosition = _player->getPosition();
    const float magnetRadius = CoinCatchRadius + 50.0f * _magnetLevel;
    auto data = GameData::getInstance();

    for (std::size_t index = _coins.size(); index > 0;)
    {
        auto& coin = _coins[--index];
        if (coin.pickupTime >= 0.0f)
        {
            coin.pickupTime += dt;
            const auto progress = std::min(1.0f, coin.pickupTime / CoinPickupTime);
            coin.node->setScale(coin.baseScale * (1.0f + 0.45f * progress));
            coin.node->setOpacity(static_cast<std::uint8_t>(255.0f * (1.0f - progress)));
            coin.node->setPositionY(coin.node->getPositionY() + 40.0f * dt);
            if (progress < 1.0f)
            {
                continue;
            }
        }
        else
        {
            auto position = coin.node->getPosition() - Vec2{0.0f, _background->getSpeed() * 0.7f * dt};
            const auto towardPlayer = playerPosition - position;
            const auto distance = towardPlayer.length();
            if (_magnetLevel > 0 && distance < magnetRadius && distance > 0.0f)
            {
                position += towardPlayer * (std::min(distance, CoinPullSpeed * dt) / distance);
            }
            coin.node->setPosition(position);

            if (position.distanceSquared(playerPosition) <= CoinCatchRadius * CoinCatchRadius)
            {
                data->addRunCoins(coin.amount);
                traceLevel("coin", data->getRunCoins());
                coin.pickupTime = 0.0f;
                continue;
            }
            if (position.y >= CoinDespawnY)
            {
                continue;
            }
        }

        coin.node->removeFromParent();
        _coins.erase(_coins.begin() + index);
    }
}

void GameScene::offerUpgrade()
{
    auto data = GameData::getInstance();
    if (data->getRunCoins() < _nextUpgradeAt)
    {
        return;
    }

    constexpr UpgradeCard cards[] = {
        UpgradeCard::TripleShot, UpgradeCard::Piercing, UpgradeCard::QuickCharge, UpgradeCard::DebrisBurst,
        UpgradeCard::CoinMagnet, UpgradeCard::ShellGuard, UpgradeCard::RapidFire, UpgradeCard::Repair,
    };
    std::vector<UpgradeCard> eligible;
    for (auto card : cards)
    {
        const bool applicable = card == UpgradeCard::CoinMagnet ? _magnetLevel < MaxMagnetLevel
                                                                  : _player->canApplyUpgrade(card);
        if (applicable && data->isCardUnlocked(card))
        {
            eligible.push_back(card);
        }
    }

    std::array<UpgradeCard, 3> choices{};
    if (eligible.size() < choices.size())
    {
        return;
    }
    for (std::size_t index = 0; index < choices.size(); ++index)
    {
        const auto selected = ax::random(static_cast<int>(index), static_cast<int>(eligible.size()) - 1);
        std::swap(eligible[index], eligible[selected]);
        choices[index] = eligible[index];
    }

    _upgradeChoice = UpgradeChoiceLayer::create(
        getContentSize(), choices, [this](UpgradeCard card) { applyCard(card); });
    if (_upgradeChoice)
    {
        addChild(_upgradeChoice, 200);
        _background->pause();
        _state = State::ChoosingUpgrade;
        traceLevel("choice", data->getRunCoins());
    }
}

void GameScene::applyCard(UpgradeCard card)
{
    if (_state != State::ChoosingUpgrade)
    {
        return;
    }
    if (card == UpgradeCard::CoinMagnet)
    {
        ++_magnetLevel;
    }
    else
    {
        _player->applyUpgrade(card);
    }
    _nextUpgradeAt += _upgradeInterval;
    _upgradeInterval += 2;
    _shownCoins = -1;
    _upgradeChoice->removeFromParent();
    _upgradeChoice = nullptr;
    _background->resume();
    _state = State::Playing;
    traceLevel("picked", static_cast<int>(card));
    updateHud();
}

void GameScene::removeFinishedObjects()
{
    const auto height = getContentSize().height;
    for (auto index = _bullets.size(); index > 0;)
    {
        auto bullet = _bullets.at(--index);
        if (bullet->getAttack() <= 0 || bullet->getPositionY() > height + bullet->getContentSize().height)
        {
            bullet->removeFromParent();
            _bullets.erase(index);
        }
    }
    for (auto index = _enemies.size(); index > 0;)
    {
        auto enemy = _enemies.at(--index);
        if (enemy->getState() == EnemyObject::EnemyState::SOUL ||
            enemy->getPositionY() < -enemy->getContentSize().height)
        {
            enemy->removeFromParent();
            _enemies.erase(index);
        }
    }
}

void GameScene::entryEnemyObject(EnemyObject* enemy)
{
    _enemies.pushBack(enemy);
    _enemyLayer->addChild(enemy);
    traceLevel("spawn", enemy->getPositionX());
}

void GameScene::entryBulletObject(BulletObject* bullet)
{
    _bullets.pushBack(bullet);
    _bulletLayer->addChild(bullet);
}

void GameScene::movePlayer(Vec2 position, TouchControlLayer::TapType type)
{
    if (_state != State::Playing)
    {
        return;
    }

    const auto size = _controls->getContentSize();
    const auto bounds = Boardwalk::centerBounds(getContentSize().width, _player->getContentSize().width * 0.5f);
    _player->setPosition(std::clamp(position.x, bounds.left, bounds.right),
                         std::clamp(position.y, 0.0f, size.height));
    if (type == TouchControlLayer::TapType::Charge)
    {
        _player->OnChage();
    }
    else
    {
        _player->OnMashinGun();
    }
}

void GameScene::endTouch(Vec2 position, TouchControlLayer::TapType type)
{
    if (_state == State::StartWait)
    {
        _tapStart->setVisible(false);
        _state = State::Starting;
        _stateTime = 0.0f;
        GameAudio::playEffect("sound/cow_jingle_start.mp3");
    }
    else
    {
        movePlayer(position, type);
    }
}
