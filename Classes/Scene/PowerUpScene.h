//
//  PowerUpScene.h
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/16.
//

#pragma once

#include "GameData.h"
#include "axmol.h"

#include <vector>

class PowerUpScene : public ax::Layer
{
public:
    static ax::Scene* createScene();
    bool init() override;

    CREATE_FUNC(PowerUpScene);

private:
    struct Row
    {
        GameData::Upgrade upgrade;
        ax::MenuItem* item;
        ax::Label* value;
        ax::Label* cost;
        const char* completedText;
    };

    void updateValues();

    ax::Label* balance_ = nullptr;
    std::vector<Row> rows_;
};
