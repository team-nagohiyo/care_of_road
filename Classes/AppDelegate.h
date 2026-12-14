#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "axmol.h"

/**
@brief    The Axmol application.

The reason for implement as private inheritance is to hide some interface call by Director.
*/
class AppDelegate : private ax::Application
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    void initGfxContextAttrs() override;

    /**
    @brief    Implement Director and Scene init code here.
    @return true    Initialize success, app continue.
    @return false   Initialize failed, app terminate.
    */
    bool applicationDidFinishLaunching() override;

    /**
    @brief  The function be called when the application enter background
    @param  the pointer of the application
    */
    void applicationDidEnterBackground() override;

    /**
    @brief  The function be called when the application enter foreground
    @param  the pointer of the application
    */
    void applicationWillEnterForeground() override;
};

#endif // _APP_DELEGATE_H_

