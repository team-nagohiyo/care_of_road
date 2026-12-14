//
//  GameData.cpp
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/16.
//

#include "GameData.h"

#include "base/UserDefault.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
template<typename T>
struct Stat
{
    T initial;
    T limit;
    T step;
    float costRate;
};

constexpr Stat<int> basePower{1, 30, 1, 1.5f};
constexpr Stat<int> chargePower{1, 30, 1, 2.2f};
constexpr Stat<float> chargeTime{1.5f, 0.2f, -0.05f, 4.3f};
constexpr Stat<float> shotCycle{1.0f, 0.2f, -0.05f, 3.8f};
constexpr Stat<float> shotSize{1.0f, 3.0f, 0.1f, 0.1f};
constexpr Stat<int> playerLife{1, 5, 1, 5.0f};
constexpr int rapidFireUnlockCost = 25;
constexpr int repairUnlockCost = 35;
constexpr auto rapidFireUnlockKey = "CardRapidFireUnlocked";
constexpr auto repairUnlockKey = "CardRepairUnlocked";

template<typename T>
T boundedValue(T value, const Stat<T>& stat)
{
    if (!std::isfinite(value))
    {
        return stat.initial;
    }
    return std::clamp(value, std::min(stat.initial, stat.limit), std::max(stat.initial, stat.limit));
}

template<typename T>
int stepIndex(T value, const Stat<T>& stat)
{
    return static_cast<int>(std::lround((boundedValue(value, stat) - stat.initial) / stat.step));
}

template<typename T>
T steppedValue(int steps, const Stat<T>& stat)
{
    return boundedValue(static_cast<T>(stat.initial + stat.step * steps), stat);
}

template<typename T>
std::optional<int> upgradeCost(T value, const Stat<T>& stat, float rate)
{
    const int steps = stepIndex(value, stat);
    if (steps >= stepIndex(stat.limit, stat))
    {
        return std::nullopt;
    }
    return static_cast<int>(std::pow(steps + 1, rate) * 10.0);
}
}

GameData::GameData()
    : groundHeightMove_(0.0f),
      gameScore_(0)
{
    loadSettingData();
}

GameData* GameData::getInstance()
{
    static GameData instance;
    return &instance;
}

void GameData::beginRun()
{
    setGameScore(0);
    runCoins_ = 0;
    runFinished_ = false;
}

void GameData::addRunCoins(int coins)
{
    if (!runFinished_ && coins > 0)
    {
        runCoins_ += std::min(coins, std::numeric_limits<int>::max() - runCoins_);
    }
}

int GameData::getRunCoins() const
{
    return runCoins_;
}

void GameData::finishRun()
{
    if (runFinished_)
    {
        return;
    }

    runFinished_ = true;
    gamePoint_ += std::min(runCoins_, std::numeric_limits<int>::max() - gamePoint_);
    if (getGameScore() > getHighScore())
    {
        ax::UserDefault::getInstance()->setIntegerForKey("HighScore", getGameScore());
    }
    saveSettingData();
}

int GameData::getGamePoint() const
{
    return gamePoint_;
}

void GameData::setGamePoint(int points)
{
    gamePoint_ = std::max(0, points);
}

int GameData::getHighScore()
{
    return std::max(0, ax::UserDefault::getInstance()->getIntegerForKey("HighScore", 0));
}

void GameData::setHighScore(int score)
{
    auto* preferences = ax::UserDefault::getInstance();
    preferences->setIntegerForKey("HighScore", std::max(0, score));
    preferences->flush();
}

void GameData::loadSettingData()
{
    auto* preferences = ax::UserDefault::getInstance();
    setGamePoint(preferences->getIntegerForKey("GamePoint", 0));
    basePower_ = boundedValue(preferences->getIntegerForKey("BasePower", basePower.initial), basePower);
    chargePower_ = boundedValue(preferences->getIntegerForKey("ChargePower", chargePower.initial), chargePower);
    const float savedChargeTime = preferences->getFloatForKey("ChargeTime", chargeTime.initial);
    chargeTime_ = steppedValue(stepIndex(savedChargeTime, chargeTime), chargeTime);
    const float savedShotCycle = preferences->getFloatForKey("ShotCycle", shotCycle.initial);
    shotCycle_ = steppedValue(stepIndex(savedShotCycle, shotCycle), shotCycle);
    shotSize_ = boundedValue(preferences->getFloatForKey("ShotSize", shotSize.initial), shotSize);
    playerHp_ = boundedValue(preferences->getIntegerForKey("PlayerHp", playerLife.initial), playerLife);
    rapidFireUnlocked_ = preferences->getBoolForKey(rapidFireUnlockKey, false);
    repairUnlocked_ = preferences->getBoolForKey(repairUnlockKey, false);
}

void GameData::saveSettingData()
{
    auto* preferences = ax::UserDefault::getInstance();
    preferences->setIntegerForKey("GamePoint", gamePoint_);
    preferences->setIntegerForKey("BasePower", boundedValue(basePower_, basePower));
    preferences->setIntegerForKey("ChargePower", boundedValue(chargePower_, chargePower));
    preferences->setFloatForKey("ChargeTime", boundedValue(chargeTime_, chargeTime));
    preferences->setFloatForKey("ShotCycle", boundedValue(shotCycle_, shotCycle));
    preferences->setFloatForKey("ShotSize", boundedValue(shotSize_, shotSize));
    preferences->setIntegerForKey("PlayerHp", boundedValue(playerHp_, playerLife));
    preferences->setBoolForKey(rapidFireUnlockKey, rapidFireUnlocked_);
    preferences->setBoolForKey(repairUnlockKey, repairUnlocked_);
    preferences->flush();
}

void GameData::resetdefaultValue()
{
    basePower_ = basePower.initial;
    chargePower_ = chargePower.initial;
    chargeTime_ = chargeTime.initial;
    shotCycle_ = shotCycle.initial;
    shotSize_ = shotSize.initial;
    playerHp_ = playerLife.initial;
}

std::optional<int> GameData::getUpgradeCost(Upgrade upgrade) const
{
    switch (upgrade)
    {
    case Upgrade::BasePower:
        return upgradeCost(basePower_, basePower, basePower.costRate);
    case Upgrade::ShotCycle:
        return upgradeCost(shotCycle_, shotCycle, shotCycle.costRate);
    case Upgrade::ChargePower:
        return upgradeCost(chargePower_, chargePower, chargePower.costRate);
    case Upgrade::ChargeTime:
        // The original upgrade screen priced charge time using the charge power rate.
        return upgradeCost(chargeTime_, chargeTime, chargePower.costRate);
    case Upgrade::PlayerLife:
        return upgradeCost(playerHp_, playerLife, playerLife.costRate);
    case Upgrade::RapidFireCard:
        if (!isCardUnlocked(UpgradeCard::RapidFire))
        {
            return rapidFireUnlockCost;
        }
        break;
    case Upgrade::RepairCard:
        if (!isCardUnlocked(UpgradeCard::Repair))
        {
            return repairUnlockCost;
        }
        break;
    }
    return std::nullopt;
}

bool GameData::purchaseUpgrade(Upgrade upgrade)
{
    const auto cost = getUpgradeCost(upgrade);
    if (!cost || gamePoint_ < *cost)
    {
        return false;
    }

    switch (upgrade)
    {
    case Upgrade::BasePower:
        basePower_ = steppedValue(stepIndex(basePower_, basePower) + 1, basePower);
        break;
    case Upgrade::ShotCycle:
        shotCycle_ = steppedValue(stepIndex(shotCycle_, shotCycle) + 1, shotCycle);
        break;
    case Upgrade::ChargePower:
        chargePower_ = steppedValue(stepIndex(chargePower_, chargePower) + 1, chargePower);
        break;
    case Upgrade::ChargeTime:
        chargeTime_ = steppedValue(stepIndex(chargeTime_, chargeTime) + 1, chargeTime);
        break;
    case Upgrade::PlayerLife:
        playerHp_ = steppedValue(stepIndex(playerHp_, playerLife) + 1, playerLife);
        break;
    case Upgrade::RapidFireCard:
        rapidFireUnlocked_ = true;
        break;
    case Upgrade::RepairCard:
        repairUnlocked_ = true;
        break;
    }

    gamePoint_ -= *cost;
    saveSettingData();
    return true;
}

bool GameData::isCardUnlocked(UpgradeCard card) const
{
    switch (card)
    {
    case UpgradeCard::TripleShot:
    case UpgradeCard::Piercing:
    case UpgradeCard::QuickCharge:
    case UpgradeCard::DebrisBurst:
    case UpgradeCard::CoinMagnet:
    case UpgradeCard::ShellGuard:
        return true;
    case UpgradeCard::RapidFire:
        return rapidFireUnlocked_;
    case UpgradeCard::Repair:
        return repairUnlocked_;
    }
    return false;
}

int GameData::getDefaultValueBasePower() { return basePower.initial; }
int GameData::getDefaultValueChargePower() { return chargePower.initial; }
float GameData::getDefaultValueChargeTime() { return chargeTime.initial; }
float GameData::getDefaultValueShotCycle() { return shotCycle.initial; }
float GameData::getDefaultValueShotSize() { return shotSize.initial; }
int GameData::getDefaultValuePlayerHp() { return playerLife.initial; }

int GameData::getAddValueBasePower() { return basePower.step; }
int GameData::getAddValueChargePower() { return chargePower.step; }
float GameData::getAddValueChargeTime() { return -chargeTime.step; }
float GameData::getAddValueShotCycle() { return -shotCycle.step; }
float GameData::getAddValueShotSize() { return shotSize.step; }
int GameData::getAddValuePlayerHp() { return playerLife.step; }

int GameData::getMaxValueBasePower() { return basePower.limit; }
int GameData::getMaxValueChargePower() { return chargePower.limit; }
float GameData::getMinValueChargeTime() { return chargeTime.limit; }
float GameData::getMinValueShotCycle() { return shotCycle.limit; }
float GameData::getMaxValueShotSize() { return shotSize.limit; }
int GameData::getMaxValuePlayerHp() { return playerLife.limit; }

float GameData::getCostRateBasePower() { return basePower.costRate; }
float GameData::getCostRateChargePower() { return chargePower.costRate; }
float GameData::getCostRateChargeTime() { return chargeTime.costRate; }
float GameData::getCostRateShotCycle() { return shotCycle.costRate; }
float GameData::getCostRateShotSize() { return shotSize.costRate; }
float GameData::getCostRatePlayerHp() { return playerLife.costRate; }
