//
//  GameData.h
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/16.
//

#pragma once

#include "UpgradeCard.h"
#include "platform/PlatformMacros.h"

#include <optional>

class GameData
{
    AX_SYNTHESIZE(float, groundHeightMove_, GroundHeightMove);
    AX_SYNTHESIZE(int, gameScore_, GameScore);
    AX_SYNTHESIZE(int, basePower_, BasePower);
    AX_SYNTHESIZE(int, chargePower_, ChargePower);
    AX_SYNTHESIZE(float, chargeTime_, ChargeTime);
    AX_SYNTHESIZE(float, shotCycle_, ShotCycle);
    AX_SYNTHESIZE(float, shotSize_, ShotSize);
    AX_SYNTHESIZE(int, playerHp_, PlayerHp);

public:
    enum class Upgrade
    {
        BasePower,
        ShotCycle,
        ChargePower,
        ChargeTime,
        PlayerLife,
        RapidFireCard,
        RepairCard
    };

    GameData();
    static GameData* getInstance();

    void beginRun();
    void addRunCoins(int coins);
    int getRunCoins() const;
    void finishRun();

    virtual int getGamePoint() const;
    virtual void setGamePoint(int points);
    int getHighScore();
    void setHighScore(int score);

    void loadSettingData();
    void saveSettingData();
    void resetdefaultValue();

    virtual int getDefaultValueBasePower();
    virtual int getDefaultValueChargePower();
    virtual float getDefaultValueChargeTime();
    virtual float getDefaultValueShotCycle();
    virtual float getDefaultValueShotSize();
    virtual int getDefaultValuePlayerHp();

    virtual int getAddValueBasePower();
    virtual int getAddValueChargePower();
    virtual float getAddValueChargeTime();
    virtual float getAddValueShotCycle();
    virtual float getAddValueShotSize();
    virtual int getAddValuePlayerHp();

    virtual int getMaxValueBasePower();
    virtual int getMaxValueChargePower();
    virtual float getMinValueChargeTime();
    virtual float getMinValueShotCycle();
    virtual float getMaxValueShotSize();
    virtual int getMaxValuePlayerHp();

    virtual float getCostRateBasePower();
    virtual float getCostRateChargePower();
    virtual float getCostRateChargeTime();
    virtual float getCostRateShotCycle();
    virtual float getCostRateShotSize();
    virtual float getCostRatePlayerHp();

    std::optional<int> getUpgradeCost(Upgrade upgrade) const;
    bool purchaseUpgrade(Upgrade upgrade);
    bool isCardUnlocked(UpgradeCard card) const;

private:
    int gamePoint_ = 0;
    int runCoins_ = 0;
    bool runFinished_ = true;
    bool rapidFireUnlocked_ = false;
    bool repairUnlocked_ = false;
};
