//
//  GameOverScene.cpp
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/22.
//

#include "GameOverScene.h"

#include "GameData.h"
#include "GameScene.h"
#include "GameTypography.h"
#include "PowerUpScene.h"
#include "RankingScene.h"
#include "RollBackgroundLayer.h"
#include "TitleScene.h"

#include <fmt/format.h>

using namespace ax;

Scene* GameOverScene::createScene()
{
    auto scene = Scene::create();
    if (!scene)
    {
        return nullptr;
    }
    auto layer = GameOverScene::create();
    if (!layer)
    {
        return nullptr;
    }
    scene->addChild(layer);
    return scene;
}

bool GameOverScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    auto data = GameData::getInstance();
    const auto scoreText = fmt::format("{:012d}", data->getGameScore());
    const auto earnedText = fmt::format("Earned {} coins", data->getRunCoins());

    auto background = RollBackgroundLayer::create();
    auto title = GameTypography::label("Game Over", 80.0f);
    auto scoreTitle = GameTypography::label("Score", 34.0f);
    auto scoreLabel = GameTypography::label(scoreText, 50.0f);
    auto earnedLabel = GameTypography::label(earnedText, 32.0f);
    auto balanceLabel = GameTypography::label("Total 0 coins", 30.0f, GameTypography::Ink, GameTypography::Weight::Medium);
    if (!background || !title || !scoreTitle || !scoreLabel || !earnedLabel || !balanceLabel)
    {
        return false;
    }

    auto director = Director::getInstance();
    const auto size = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const auto center = origin + size * 0.5f;

    addChild(background, 0);
    title->enableOutline(GameTypography::Cream, 3.0f);
    title->setPosition(center + Vec2{0.0f, 300.0f});
    addChild(title, 10);
    scoreTitle->enableOutline(GameTypography::Cream, 1.5f);
    scoreTitle->setPosition(center.x, origin.y + size.height * 0.625f);
    addChild(scoreTitle, 3);
    scoreLabel->enableOutline(GameTypography::Cream, 2.0f);
    scoreLabel->setPosition(center + Vec2{0.0f, 50.0f});
    addChild(scoreLabel, 2);
    earnedLabel->setPosition(center);
    addChild(earnedLabel, 2);
    balanceLabel->setPosition(center + Vec2{0.0f, -45.0f});
    addChild(balanceLabel, 2);

    const struct
    {
        const char* text;
        float width;
        float height;
        float y;
        Scene* (*createScene)();
    } buttons[] = {
        {"retry", 107.0f, 43.0f, 270.0f, GameScene::createScene},
        {"power up", 188.0f, 41.0f, 220.0f, PowerUpScene::createScene},
        {"ranking", 150.0f, 48.0f, 170.0f, RankingScene::createScene},
        {"top menu", 189.0f, 46.0f, 120.0f, TitleScene::createScene},
    };

    Vector<MenuItem*> items;
    for (const auto& button : buttons)
    {
        auto item = GameTypography::button(button.text, button.width, button.height,
            [createScene = button.createScene](Object*) {
                if (auto scene = createScene())
                {
                    Director::getInstance()->replaceScene(scene);
                }
            }, 30.0f);
        if (!item)
        {
            AXLOGE("Could not create game-over button {}", button.text);
            return false;
        }
        item->setPosition(center.x, origin.y + button.y);
        items.pushBack(item);
    }

    auto menu = Menu::createWithArray(items);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 1);

    data->finishRun();
    balanceLabel->setString(fmt::format("Total {} coins", data->getGamePoint()));
    return true;
}
