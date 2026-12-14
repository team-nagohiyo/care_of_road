//
//  RankingScene.cpp
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/16.
//

#include "RankingScene.h"

#include "GameData.h"
#include "GameTypography.h"
#include "RollBackgroundLayer.h"
#include "TitleScene.h"

#include <fmt/format.h>

using namespace ax;

Scene* RankingScene::createScene()
{
    auto scene = Scene::create();
    auto layer = RankingScene::create();
    if (!scene || !layer)
    {
        return nullptr;
    }
    scene->addChild(layer);
    return scene;
}

bool RankingScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    const auto scoreText = fmt::format("{:012d}", GameData::getInstance()->getHighScore());
    auto background = RollBackgroundLayer::create();
    auto title = GameTypography::label("Ranking", 80.0f);
    auto scoreTitle = GameTypography::label("Score", 34.0f);
    auto scoreLabel = GameTypography::label(scoreText, 50.0f);
    auto topItem = GameTypography::button("top menu", 189.0f, 46.0f, [](Object*) {
        if (auto scene = TitleScene::createScene())
        {
            Director::getInstance()->replaceScene(scene);
        }
    }, 30.0f);
    if (!background || !title || !scoreTitle || !scoreLabel || !topItem)
    {
        return false;
    }

    auto director = Director::getInstance();
    const auto size = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const auto center = origin + size * 0.5f;

    addChild(background, 0);
    title->enableOutline(GameTypography::Cream, 3.0f);
    title->setPosition(center.x, origin.y + size.height * 0.75f);
    addChild(title, 10);
    scoreTitle->enableOutline(GameTypography::Cream, 1.5f);
    scoreTitle->setPosition(center.x, origin.y + size.height * 0.625f);
    addChild(scoreTitle, 3);
    scoreLabel->enableOutline(GameTypography::Cream, 2.0f);
    scoreLabel->setPosition(center);
    addChild(scoreLabel, 2);

    topItem->setPosition(center.x, origin.y + 70.0f);
    auto menu = Menu::createWithItem(topItem);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 1);
    return true;
}
