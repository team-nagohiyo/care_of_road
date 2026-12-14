//
//  TitleScene.h
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/14.
//
//

#pragma once

#include "axmol.h"

class TitleScene : public ax::Layer
{
public:
    static ax::Scene* createScene();
    bool init() override;

    CREATE_FUNC(TitleScene);
};
