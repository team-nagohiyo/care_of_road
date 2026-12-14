// Originally created by ooharayukio on 2015/09/17.

#pragma once

class BulletObject;
class EnemyObject;
class GameScene;

class GameMediator
{
public:
    static GameMediator* getInstance();

    void setMediateGameScene(GameScene* scene) { _scene = scene; }
    void clearMediateGameScene(GameScene* scene);
    void entryBulletObjectToField(BulletObject* bullet);
    void entryEnemyObjectToField(EnemyObject* enemy);

private:
    GameScene* _scene = nullptr;
};
