#import <UIKit/UIKit.h>
#import "platform/ios/AxmolAppController.h"

#include "AppDelegate.h"

int main(int argc, char* argv[])
{
    @autoreleasepool
    {
        AppDelegate app;
        return UIApplicationMain(argc, argv, nil, NSStringFromClass([AxmolAppController class]));
    }
}
