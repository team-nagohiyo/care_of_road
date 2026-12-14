#pragma once

#include "UpgradeCard.h"
#include "axmol.h"

#include <array>
#include <functional>

class UpgradeChoiceLayer : public ax::Layer
{
public:
    static UpgradeChoiceLayer* create(const ax::Size& size,
                                      const std::array<UpgradeCard, 3>& cards,
                                      std::function<void(UpgradeCard)> onChoose);

private:
    bool initWithCards(const ax::Size& size,
                       const std::array<UpgradeCard, 3>& cards,
                       std::function<void(UpgradeCard)> onChoose);

    std::function<void(UpgradeCard)> onChoose_;
};
