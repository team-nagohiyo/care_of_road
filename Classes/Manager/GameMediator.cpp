// Originally created by ooharayukio on 2015/09/17.

#include "GameMediator.h"

#include "GameScene.h"

GameMediator* GameMediator::getInstance()
{
    static GameMediator instance;
    return &instance;
}

void GameMediator::clearMediateGameScene(GameScene* scene)
{
    if (_scene == scene)
    {
        _scene = nullptr;
    }
}

void GameMediator::entryBulletObjectToField(BulletObject* bullet)
{
    if (_scene)
    {
        _scene->entryBulletObject(bullet);
    }
}

void GameMediator::entryEnemyObjectToField(EnemyObject* enemy)
{
    if (_scene)
    {
        _scene->entryEnemyObject(enemy);
    }
}
