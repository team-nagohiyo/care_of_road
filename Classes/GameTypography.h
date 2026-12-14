#pragma once

#include "2d/Label.h"
#include "2d/MenuItem.h"

#include <functional>
#include <string_view>

namespace GameTypography
{
enum class Weight { Medium, Bold };

inline const ax::Color4B Ink{61, 34, 23, 255};
inline const ax::Color4B Cream{255, 226, 169, 255};

inline ax::Label* label(std::string_view text, float size, const ax::Color4B& color = Ink,
                        Weight weight = Weight::Bold)
{
    const auto font = weight == Weight::Bold ? "fonts/ZenMaruGothic-Bold.ttf" : "fonts/ZenMaruGothic-Medium.ttf";
    auto* result = ax::Label::createWithTTF(text, font, size);
    if (result)
    {
        result->setTextColor(color);
    }
    return result;
}

inline ax::MenuItem* button(std::string_view text, float width, float height,
                            std::function<void(ax::Object*)> callback, float size = 34.0f)
{
    auto* title = label(text, size, Cream);
    auto* item = ax::MenuItem::create(callback);
    if (!title || !item)
    {
        return nullptr;
    }

    title->enableOutline(Ink, 2);
    title->setPosition(width * 0.5f, height * 0.5f);
    item->setContentSize({width, height});
    item->addChild(title);
    item->setCallbackSelected([title](ax::Object*) { title->setTextColor(ax::Color4B::WHITE); },
                              [title](ax::Object*) { title->setTextColor(Cream); });
    return item;
}
}
