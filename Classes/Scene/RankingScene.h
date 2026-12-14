//
//  RankingScene.h
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/16.
//

#pragma once

#include "axmol.h"

class RankingScene : public ax::Layer
{
public:
    static ax::Scene* createScene();
    bool init() override;

    CREATE_FUNC(RankingScene);
};
