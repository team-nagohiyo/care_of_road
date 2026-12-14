#include "AppDelegate.h"

#include <jni.h>
#include <memory>

namespace
{
std::unique_ptr<AppDelegate> appDelegate;
}

void axmol_android_app_init(JNIEnv*)
{
    appDelegate = std::make_unique<AppDelegate>();
}
