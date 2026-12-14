//
//  PowerUpScene.cpp
//  care_of_road
//
//  Created by 大原幸夫 on 2015/09/16.
//

#include "PowerUpScene.h"

#include "GameTypography.h"
#include "RollBackgroundLayer.h"
#include "TitleScene.h"

#include <fmt/format.h>

#include <algorithm>
#include <string>

using namespace ax;

namespace
{
using Upgrade = GameData::Upgrade;

constexpr float layoutWidth = 640.0f;
constexpr float layoutHeight = 960.0f;
constexpr float rowWidth = 600.0f;
constexpr float rowHeight = 78.0f;
constexpr float rowSpacing = 88.0f;
const Color4B panelColor{255, 239, 211, 224};
const Color4B warmBrown{102, 65, 43, 255};

struct UpgradeRow
{
    Upgrade upgrade;
    const char* label;
    const char* completedText = "Max";
};

constexpr UpgradeRow rowSpecs[] = {
    {Upgrade::BasePower, "Shot Power"},
    {Upgrade::ShotCycle, "Shot Cycle"},
    {Upgrade::ChargePower, "Charge Power"},
    {Upgrade::ChargeTime, "Charge Time"},
    {Upgrade::PlayerLife, "Player Life"},
    {Upgrade::RapidFireCard, "Rapid Fire", "Unlocked"},
    {Upgrade::RepairCard, "Repair", "Unlocked"},
};

std::string formatValue(const GameData& data, Upgrade upgrade)
{
    switch (upgrade)
    {
    case Upgrade::BasePower:
        return fmt::format("Lv {}", data.getBasePower());
    case Upgrade::ShotCycle:
        return fmt::format("{:.2f} s", data.getShotCycle());
    case Upgrade::ChargePower:
        return fmt::format("Lv {}", data.getChargePower());
    case Upgrade::ChargeTime:
        return fmt::format("{:.2f} s", data.getChargeTime());
    case Upgrade::PlayerLife:
        return fmt::format("{} HP", data.getPlayerHp());
    case Upgrade::RapidFireCard:
    case Upgrade::RepairCard:
        return "Run card";
    }
    return {};
}
}

Scene* PowerUpScene::createScene()
{
    auto* layer = PowerUpScene::create();
    if (!layer)
    {
        return nullptr;
    }

    auto* scene = Scene::create();
    scene->addChild(layer);
    return scene;
}

bool PowerUpScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    auto* director = Director::getInstance();
    const auto visibleSize = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();

    auto* background = RollBackgroundLayer::create();
    auto* shade = LayerColor::create(Color4B(0, 0, 0, 127), visibleSize.width, visibleSize.height);
    auto* title = GameTypography::label("Power Up", 80.0f, GameTypography::Cream);
    balance_ = GameTypography::label("0 coins", 36.0f, GameTypography::Cream);
    if (!background || !shade || !title || !balance_)
    {
        return false;
    }

    addChild(background);
    shade->setPosition(origin);
    addChild(shade, 1);

    // Keep the original portrait layout readable on both portrait and landscape screens.
    auto* layout = Node::create();
    const float scale = std::min(visibleSize.width / layoutWidth, visibleSize.height / layoutHeight);
    layout->setScale(scale);
    layout->setPosition(origin + (visibleSize - Size(layoutWidth, layoutHeight) * scale) * 0.5f);
    addChild(layout, 2);

    title->enableOutline(GameTypography::Ink, 3.0f);
    title->setPosition(layoutWidth * 0.5f, 880.0f);
    balance_->enableOutline(GameTypography::Ink, 2.0f);
    balance_->setPosition(layoutWidth * 0.5f, 780.0f);
    layout->addChild(title);
    layout->addChild(balance_);

    Vector<MenuItem*> items;
    float rowY = 712.0f;
    for (const auto& spec : rowSpecs)
    {
        auto* item = MenuItem::create([this, upgrade = spec.upgrade](Object*) {
            GameData::getInstance()->purchaseUpgrade(upgrade);
            updateValues();
        });
        auto* panel = LayerColor::create(panelColor, rowWidth, rowHeight);
        auto* label = GameTypography::label(spec.label, 28.0f);
        auto* value = GameTypography::label("0", 22.0f, warmBrown, GameTypography::Weight::Medium);
        auto* cost = GameTypography::label("0 coins", 28.0f);
        if (!item || !panel || !label || !value || !cost)
        {
            return false;
        }

        label->setAnchorPoint(Vec2(0.0f, 0.5f));
        label->setPosition(24.0f, 56.0f);
        value->setAnchorPoint(Vec2(0.0f, 0.5f));
        value->setPosition(24.0f, 20.0f);
        cost->setAnchorPoint(Vec2(1.0f, 0.5f));
        cost->setPosition(rowWidth - 24.0f, rowHeight * 0.5f);
        panel->addChild(label);
        panel->addChild(value);
        panel->addChild(cost);

        item->setContentSize(Size(rowWidth, rowHeight));
        item->setPosition(layoutWidth * 0.5f, rowY);
        item->addChild(panel);
        items.pushBack(item);
        rows_.push_back({spec.upgrade, item, value, cost, spec.completedText});
        rowY -= rowSpacing;
    }

    auto* topMenu = GameTypography::button("top menu", 189.0f, 46.0f, [](Object*) {
        if (auto* next = TitleScene::createScene())
        {
            Director::getInstance()->replaceScene(next);
        }
    }, 30.0f);
    if (!topMenu)
    {
        return false;
    }
    topMenu->setPosition(layoutWidth * 0.5f, 70.0f);
    items.pushBack(topMenu);

    auto* menu = Menu::createWithArray(items);
    menu->setPosition(Vec2::ZERO);
    layout->addChild(menu);
    updateValues();
    return true;
}

void PowerUpScene::updateValues()
{
    const auto& data = *GameData::getInstance();
    balance_->setString(fmt::format("{} coins", data.getGamePoint()));
    for (const auto& row : rows_)
    {
        row.value->setString(formatValue(data, row.upgrade));
        const auto cost = data.getUpgradeCost(row.upgrade);
        const bool canBuy = cost && data.getGamePoint() >= *cost;
        row.cost->setString(cost ? fmt::format("{} coins", *cost) : row.completedText);
        row.cost->setTextColor(canBuy ? GameTypography::Ink : warmBrown);
        row.item->setEnabled(canBuy);
    }
}
