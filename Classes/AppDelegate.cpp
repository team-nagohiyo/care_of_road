#include "AppDelegate.h"
#include "GameAudio.h"
#include "GroupLogoScene.h"

using namespace ax;

AppDelegate::AppDelegate() {

}

AppDelegate::~AppDelegate() 
{
}

void AppDelegate::initGfxContextAttrs()
{
    GfxContextAttrs attrs = {8, 8, 8, 8, 24, 8, 0};
    RenderView::setGfxContextAttrs(attrs);
}

bool AppDelegate::applicationDidFinishLaunching()
{
    auto director = Director::getInstance();
    auto renderView = director->getRenderView();
    if (!renderView)
    {
#if AX_TARGET_PLATFORM == AX_PLATFORM_LINUX
        renderView = RenderViewImpl::createWithRect("My Game", Rect(0, 0, 480, 720));
#else
        renderView = RenderViewImpl::create("My Game");
#endif
        if (!renderView)
        {
            return false;
        }
        director->setRenderView(renderView);
    }

#if AX_TARGET_PLATFORM == AX_PLATFORM_LINUX
    renderView->setIcon("icon/app_icon.png");
#endif
    renderView->setDesignResolutionSize(640.0f, 960.0f, ResolutionPolicy::SHOW_ALL);

    director->setAnimationInterval(1.0f / 60.0f);
    auto scene = GroupLogoScene::createScene();
    if (!scene)
    {
        return false;
    }

    director->runWithScene(scene);
    return true;
}

void AppDelegate::applicationDidEnterBackground()
{
    Director::getInstance()->stopAnimation();
    GameAudio::pause();
}

void AppDelegate::applicationWillEnterForeground()
{
    Director::getInstance()->startAnimation();
    GameAudio::resume();
}
