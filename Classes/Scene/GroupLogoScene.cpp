//
//  GroupLogoScene.cpp
//  care_of_road
//
//  Created by 大原幸夫 on 2016/01/31.
//

#include "GroupLogoScene.h"

#include "TitleScene.h"

using namespace ax;

Scene* GroupLogoScene::createScene()
{
    auto scene = Scene::create();
    auto layer = GroupLogoScene::create();
    if (!scene || !layer)
    {
        return nullptr;
    }
    scene->addChild(layer);
    return scene;
}

bool GroupLogoScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    auto director = Director::getInstance();
    const auto size = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    auto background = LayerColor::create(Color4B::WHITE, size.width, size.height);
    auto logo = Sprite::create("icon/nagohiyo_mark_4.png");
    if (!background || !logo)
    {
        return false;
    }

    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(origin);
    addChild(background, 0);
    logo->setScale(0.5f);
    logo->setPosition(origin + size * 0.5f);
    addChild(logo, 1);

    runAction(Sequence::createWithTwoActions(DelayTime::create(2.0f), CallFunc::create([] {
        if (auto scene = TitleScene::createScene())
        {
            Director::getInstance()->replaceScene(scene);
        }
        else
        {
            AXLOGE("Could not load the title scene");
        }
    })));
    return true;
}
