#include "UpgradeChoiceLayer.h"

#include "GameTypography.h"

#include <algorithm>
#include <new>
#include <utility>

using namespace ax;

namespace
{
constexpr Size designSize{640.0f, 960.0f};
constexpr Size cardSize{552.0f, 126.0f};
constexpr float iconSize = 76.0f;
constexpr float textLeft = 128.0f;
const Color3B cardFace{255, 236, 204};
const Color3B selectedFace{255, 214, 148};

struct CardPresentation
{
    const char* name;
    const char* effect;
    const char* icon;
};

constexpr CardPresentation presentationFor(UpgradeCard card)
{
    switch (card)
    {
    case UpgradeCard::TripleShot:
        return {"Triple Shot", "Fire in three directions.", "game/cards/triple_shot.png"};
    case UpgradeCard::Piercing:
        return {"Piercing", "Shots pass through one more target.", "game/cards/piercing.png"};
    case UpgradeCard::QuickCharge:
        return {"Quick Charge", "Charge shots build up faster.", "game/cards/quick_charge.png"};
    case UpgradeCard::DebrisBurst:
        return {"Debris Burst", "Charged kills trigger a shrapnel chain.", "game/cards/debris_burst.png"};
    case UpgradeCard::CoinMagnet:
        return {"Coin Magnet", "Pull in coins from farther away.", "game/cards/coin_magnet.png"};
    case UpgradeCard::ShellGuard:
        return {"Shell Guard", "Absorb one hit.", "game/cards/shell_guard.png"};
    case UpgradeCard::RapidFire:
        return {"Rapid Fire", "Normal shots fire faster.", "game/cards/rapid_fire.png"};
    case UpgradeCard::Repair:
        return {"Repair", "Restore one life.", "game/cards/repair.png"};
    }
    return {};
}
}

UpgradeChoiceLayer* UpgradeChoiceLayer::create(const Size& size,
                                              const std::array<UpgradeCard, 3>& cards,
                                              std::function<void(UpgradeCard)> onChoose)
{
    auto* layer = new (std::nothrow) UpgradeChoiceLayer;
    if (layer && layer->initWithCards(size, cards, std::move(onChoose)))
    {
        layer->autorelease();
        return layer;
    }
    delete layer;
    return nullptr;
}

bool UpgradeChoiceLayer::initWithCards(const Size& size,
                                       const std::array<UpgradeCard, 3>& cards,
                                       std::function<void(UpgradeCard)> onChoose)
{
    if (!Layer::init() || !onChoose || size.width <= 0.0f || size.height <= 0.0f)
    {
        return false;
    }
    setContentSize(size);
    onChoose_ = std::move(onChoose);

    auto* shade = LayerColor::create(Color4B{33, 22, 17, 219}, size.width, size.height);
    auto* layout = Node::create();
    auto* heading = GameTypography::label("Choose an upgrade", 48.0f, GameTypography::Cream);
    if (!shade || !layout || !heading)
    {
        return false;
    }

    addChild(shade);
    const float scale = std::min(size.width / designSize.width, size.height / designSize.height);
    layout->setScale(scale);
    layout->setPosition((size - designSize * scale) * 0.5f);
    addChild(layout, 1);

    heading->setPosition(designSize.width * 0.5f, 748.0f);
    layout->addChild(heading);

    Vector<MenuItem*> items;
    float rowY = 608.0f;
    for (const auto card : cards)
    {
        const auto presentation = presentationFor(card);
        if (!presentation.name)
        {
            return false;
        }

        auto* item = MenuItem::create([this, card](Object*) {
            if (auto callback = std::exchange(onChoose_, {}))
            {
                callback(card);
            }
        });
        auto* shadow = LayerColor::create(Color4B{12, 8, 6, 180}, cardSize.width, cardSize.height);
        auto* face = LayerColor::create(Color4B{cardFace}, cardSize.width, cardSize.height);
        auto* accent = LayerColor::create(Color4B{196, 115, 50, 255}, 8.0f, cardSize.height);
        auto* name = GameTypography::label(presentation.name, 36.0f);
        auto* effect = GameTypography::label(presentation.effect, 22.0f, Color4B{91, 58, 38, 255},
                                             GameTypography::Weight::Medium);
        if (!item || !shadow || !face || !accent || !name || !effect)
        {
            return false;
        }

        shadow->setPosition(0.0f, -6.0f);
        item->setContentSize(cardSize);
        item->setPosition(designSize.width * 0.5f, rowY);
        item->addChild(shadow);
        item->addChild(face);
        face->addChild(accent);

        if (auto* icon = Sprite::create(presentation.icon))
        {
            icon->setScale(iconSize / icon->getContentSize().width);
            icon->setPosition(66.0f, cardSize.height * 0.5f);
            face->addChild(icon);
        }

        name->setAnchorPoint({0.0f, 0.5f});
        name->setPosition(textLeft, 84.0f);
        face->addChild(name);
        effect->setAnchorPoint({0.0f, 0.5f});
        effect->setPosition(textLeft, 40.0f);
        face->addChild(effect);
        item->setCallbackSelected([face](Object*) { face->setColor(selectedFace); },
                                  [face](Object*) { face->setColor(cardFace); });

        items.pushBack(item);
        rowY -= 150.0f;
    }

    auto* menu = Menu::createWithArray(items);
    auto* blocker = EventListenerTouchOneByOne::create();
    if (!menu || !blocker)
    {
        return false;
    }
    menu->setPosition(Vec2::ZERO);
    menu->setEnabled(false);
    layout->addChild(menu, 1);

    // The menu gets the first chance to claim a new touch. Consume taps outside the cards too.
    blocker->setSwallowTouches(true);
    blocker->onTouchBegan = [](Touch*, Event*) { return true; };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(blocker, this);

    // Let the touch that brought up the panel complete before opening the menu.
    scheduleOnce([menu](float) { menu->setEnabled(true); }, 0.16f, "enable-upgrade-menu");
    return true;
}
