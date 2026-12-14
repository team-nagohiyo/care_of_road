#pragma once

#include <cstddef>

class EnemyGenerator
{
public:
    static EnemyGenerator* getInstance();

    void setSpawnArea(float fieldWidth, float height)
    {
        _fieldWidth = fieldWidth;
        _spawnHeight = height;
    }
    double getElapsedPlayTime() const { return _elapsed; }

    void updateSchedule(float dt);
    void reset();

private:
    float _fieldWidth = 0.0f;
    float _spawnHeight = 0.0f;
    double _elapsed = 0.0;
    std::size_t _nextWave = 0;
};
