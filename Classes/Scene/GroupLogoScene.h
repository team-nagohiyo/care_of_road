//
//  GroupLogoScene.h
//  care_of_road
//
//  Created by 大原幸夫 on 2016/01/31.
//

#pragma once

#include "axmol.h"

class GroupLogoScene : public ax::Layer
{
public:
    static ax::Scene* createScene();
    bool init() override;

    CREATE_FUNC(GroupLogoScene);
};
