#include "AppDelegate.h"

#include <cstdlib>

int main()
{
    AppDelegate app;
    auto fileUtils = ax::FileUtils::getInstance();
    if (!fileUtils)
    {
        return EXIT_FAILURE;
    }

    fileUtils->setDefaultResourceRootPath(ax::FileUtils::getAppRoot() + AX_CONTENT_DIR);
    return ax::Application::getInstance()->run();
}
