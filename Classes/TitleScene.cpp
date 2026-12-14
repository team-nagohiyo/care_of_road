//
//  TitleScene.cpp
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/14.
//
//

#include "TitleScene.h"

#include "GameAudio.h"
#include "GameData.h"
#include "GameScene.h"
#include "GameTypography.h"
#include "PowerUpScene.h"
#include "RankingScene.h"
#include "RollBackgroundLayer.h"

#include <algorithm>
#include <array>

using namespace ax;

namespace
{
constexpr float MenuWidth = 300.0f;
constexpr float MenuHeight = 64.0f;

DrawNode* makeWordmarkPaper()
{
    auto* paper = DrawNode::create();
    if (!paper)
    {
        return nullptr;
    }
    paper->setBlendFunc(BlendFunc::ALPHA_NON_PREMULTIPLIED);
    paper->properties.setFactor(1.0f);

    constexpr std::array<Vec2, 5> sheet{{
        {-268.0f, -74.0f}, {268.0f, -74.0f}, {268.0f, 49.0f}, {243.0f, 74.0f}, {-268.0f, 74.0f},
    }};
    auto shadow = sheet;
    for (auto& corner : shadow)
    {
        corner += Vec2{4.0f, -7.0f};
    }
    paper->drawSolidPoly(shadow.data(), shadow.size(), Color4F(0.20f, 0.16f, 0.10f, 0.24f),
                         0.0f, Color4F::TRANSPARENT, true);
    paper->drawSolidPoly(sheet.data(), sheet.size(), Color4F(1.0f, 0.96f, 0.84f, 0.98f),
                         1.6f, Color4F(0.74f, 0.53f, 0.30f, 0.84f), true);

    constexpr Vec2 fold[] = {{243.0f, 49.0f}, {268.0f, 49.0f}, {243.0f, 74.0f}};
    paper->drawSolidPoly(fold, 3, Color4F(0.92f, 0.79f, 0.57f, 1.0f),
                         0.0f, Color4F::TRANSPARENT, true);
    return paper;
}

DrawNode* makeButtonSurface(const Color4F& color)
{
    auto* surface = DrawNode::create();
    if (!surface)
    {
        return nullptr;
    }
    surface->setBlendFunc(BlendFunc::ALPHA_NON_PREMULTIPLIED);
    surface->properties.setFactor(1.0f);

    const Vec2 left{42.0f, MenuHeight * 0.5f};
    const Vec2 right{MenuWidth - 42.0f, MenuHeight * 0.5f};
    surface->drawSegment(left - Vec2{0.0f, 3.0f}, right - Vec2{0.0f, 3.0f}, 52.0f,
                         Color4F(0.19f, 0.14f, 0.08f, 0.21f));
    surface->drawSegment(left, right, 52.0f, Color4F(1.0f, 0.91f, 0.72f, 0.76f));
    surface->drawSegment(left, right, 48.0f, color);
    return surface;
}
}

Scene* TitleScene::createScene()
{
    auto scene = Scene::create();
    auto layer = TitleScene::create();
    if (!scene || !layer)
    {
        return nullptr;
    }

    scene->addChild(layer);
    return scene;
}

bool TitleScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    auto background = RollBackgroundLayer::create();
    auto titleSprite = Sprite::create("str/logo_care_of_way.png");
    auto paper = makeWordmarkPaper();
    if (!background || !titleSprite || !paper)
    {
        return false;
    }

    auto director = Director::getInstance();
    const auto size = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();

    addChild(background, 0);
    paper->setScale(std::min(1.0f, size.width / 640.0f));
    paper->setPosition(origin + size * 0.5f + Vec2{0.0f, 300.0f});
    titleSprite->setScale(456.0f / titleSprite->getContentSize().width);
    paper->addChild(titleSprite);
    addChild(paper, 10);

    const Color4F secondaryButton{0.43f, 0.32f, 0.20f, 0.95f};
    const struct
    {
        const char* text;
        float y;
        Color4F color;
        Scene* (*createScene)();
    } buttons[] = {
        {"Game Start", 270.0f, Color4F(0.22f, 0.43f, 0.30f, 0.96f), GameScene::createScene},
        {"Power Up", 170.0f, secondaryButton, PowerUpScene::createScene},
        {"Ranking", 70.0f, secondaryButton, RankingScene::createScene},
    };

    Vector<MenuItem*> items;
    for (const auto& button : buttons)
    {
        auto item = GameTypography::button(button.text, MenuWidth, MenuHeight, [createScene = button.createScene](Object*) {
            if (auto scene = createScene())
            {
                Director::getInstance()->replaceScene(scene);
            }
        }, 42.0f);
        auto* surface = makeButtonSurface(button.color);
        if (!item || !surface)
        {
            return false;
        }
        item->addChild(surface, -1);
        item->setPosition(origin + Vec2{size.width * 0.5f, button.y});
        items.pushBack(item);
    }

    auto menu = Menu::createWithArray(items);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 1);

    auto data = GameData::getInstance();
    data->loadSettingData();
    data->saveSettingData();
    GameAudio::playMusic("sound/cow_bgm_Sunrise.mp3", true);

    return true;
}
