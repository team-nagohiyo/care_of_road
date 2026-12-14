//
//  GameOverScene.h
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/22.
//

#pragma once

#include "axmol.h"

class GameOverScene : public ax::Layer
{
public:
    static ax::Scene* createScene();
    bool init() override;

    CREATE_FUNC(GameOverScene);
};
