#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "axmol.h"

class HelloWorld : public ax::Layer
{
public:
    // there's no 'id' in cpp, so we recommend returning the class instance pointer
    static ax::Scene* createScene();

    bool init() override;
    
    // a selector callback
    void menuCloseCallback(ax::Object* sender);
    
    // implement the "static create()" method manually
    CREATE_FUNC(HelloWorld);
};

#endif // __HELLOWORLD_SCENE_H__
