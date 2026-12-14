#include "EnemyGenerator.h"

#include "Boardwalk.h"
#include "EnemyObject.h"
#include "GameLevelPlanner.h"
#include "GameMediator.h"

EnemyGenerator* EnemyGenerator::getInstance()
{
    static EnemyGenerator instance;
    return &instance;
}

void EnemyGenerator::updateSchedule(float dt)
{
    _elapsed += dt;
    const auto wave = GameLevelPlanner::waveAt(_nextWave);
    if (_elapsed < wave.at)
    {
        return;
    }
    ++_nextWave;

    const auto spawn = [this](const GameLevelPlanner::Hazard& hazard) {
        auto* enemy = EnemyObject::create(static_cast<int>(hazard.kind));
        if (!enemy)
        {
            return;
        }

        enemy->setLife(hazard.hitPoints);
        enemy->setMaxLife(hazard.hitPoints);
        const auto bounds = Boardwalk::centerBounds(_fieldWidth, enemy->getContentSize().width * 0.5f);
        const auto fraction = GameLevelPlanner::laneFraction(hazard.lane);
        const auto x = bounds.left + (bounds.right - bounds.left) * fraction;
        enemy->setPosition(ax::Vec2(x, _spawnHeight));
        GameMediator::getInstance()->entryEnemyObjectToField(enemy);
    };

    spawn(wave.first);
    if (wave.second)
    {
        spawn(*wave.second);
    }
}

void EnemyGenerator::reset()
{
    _elapsed = 0.0;
    _nextWave = 0;
}
