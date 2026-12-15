#/****************************************************************************
# Copyright (c) 2013-2014 cocos2d-x.org
#
# http://www.cocos2d-x.org
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:

# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.

# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
# ****************************************************************************/
cmake_minimum_required(VERSION 3.23)
project(MyGame LANGUAGES C CXX)
set(APP_NAME MyGame)

if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
  if(NOT XCODE OR CMAKE_VERSION VERSION_LESS 3.28)
    message(FATAL_ERROR "The iOS build requires the Xcode generator and CMake 3.28 or later.")
  endif()
  enable_language(OBJCXX)
  set(CMAKE_XCODE_GENERATE_TOP_LEVEL_PROJECT_ONLY TRUE)
elseif(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT ANDROID)
  message(FATAL_ERROR "The Axmol build currently supports Linux, iOS, and Android.")
endif()

set(AX_ROOT "$ENV{AX_ROOT}" CACHE PATH "Path to an Axmol 2.11.8 checkout")
get_filename_component(_AX_ROOT "${AX_ROOT}" ABSOLUTE)
if(NOT AX_ROOT OR NOT EXISTS "${_AX_ROOT}/core/CMakeLists.txt")
  message(FATAL_ERROR "Set AX_ROOT to an Axmol 2.11.8 checkout. See README.md.")
endif()

find_program(PWSH_EXECUTABLE NAMES pwsh NO_CMAKE_FIND_ROOT_PATH REQUIRED)
find_program(AXSLCC_EXE NAMES axslcc HINTS "${_AX_ROOT}/tools/external/axslcc" NO_CMAKE_FIND_ROOT_PATH REQUIRED)

# The current game uses the 2D renderer. These features can be enabled as needed.
set(AX_EXT_HINT OFF CACHE BOOL "Enable optional Axmol extensions by default")
set(AX_ENABLE_3D OFF CACHE BOOL "Enable Axmol 3D support")
set(AX_ENABLE_PHYSICS OFF CACHE BOOL "Enable Axmol physics support")
set(AX_ENABLE_AUDIO ON CACHE BOOL "Enable Axmol audio support")
set(AX_ENABLE_OPUS OFF CACHE BOOL "Enable Opus audio decoding")
set(AX_ENABLE_VLC_MEDIA OFF CACHE BOOL "Enable Axmol VLC support")
set(AX_ENABLE_CONSOLE OFF CACHE BOOL "Enable the Axmol debug console")
set(AX_ENABLE_HTTP OFF CACHE BOOL "Enable the Axmol HTTP client")
set(AX_ENABLE_WEBSOCKET OFF CACHE BOOL "Enable the Axmol WebSocket client")
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  set(AX_WITH_CURL OFF CACHE BOOL "Build with Axmol's bundled curl")
endif()
set(AX_WITH_DOCTEST OFF CACHE BOOL "Enable Axmol's doctest support")
set(AX_UPDATE_BUILD_VERSION OFF CACHE BOOL "Update the build version in the Axmol checkout")
set(CMAKE_TLS_VERIFY ON)

list(APPEND CMAKE_MODULE_PATH "${_AX_ROOT}/cmake/Modules")
include(AXBuildSet)
add_subdirectory("${_AX_ROOT}/core" "${ENGINE_BINARY_PATH}/axmol/core")

set(game_sources
  Classes/AppDelegate.cpp
  Classes/GameAudio.cpp
  Classes/HelloWorldScene.cpp
  Classes/Manager/EnemyGenerator.cpp
  Classes/Manager/GameData.cpp
  Classes/Manager/GameLevelPlanner.cpp
  Classes/Manager/GameMediator.cpp
  Classes/Object/BulletObject.cpp
  Classes/Object/EnemyObject.cpp
  Classes/Object/HitObject.cpp
  Classes/Object/PlayerObject.cpp
  Classes/RollBackgroundLayer.cpp
  Classes/Scene/GameOverScene.cpp
  Classes/Scene/GameScene.cpp
  Classes/Scene/GroupLogoScene.cpp
  Classes/Scene/PowerUpScene.cpp
  Classes/Scene/RankingScene.cpp
  Classes/Scene/UpgradeChoiceLayer.cpp
  Classes/TitleScene.cpp
  Classes/TouchControlLayer.cpp
)
set(game_resources "${CMAKE_CURRENT_SOURCE_DIR}/Resources")

if(ANDROID)
  add_library(MyGame SHARED ${game_sources} proj.android/app/jni/main.cpp)
  if(NOT BUILD_SHARED_LIBS)
    target_link_libraries(MyGame -Wl,--whole-archive cpp_android_spec -Wl,--no-whole-archive)
  endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
  set(ios_project "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/ios")
  set(ios_bundle_resources
    "${ios_project}/LaunchScreen.storyboard"
    "${ios_project}/Default-667h@2x.png"
    "${ios_project}/Assets.xcassets"
  )
  ax_mark_multi_resources(ios_resources RES_TO "Resources" FOLDERS "${game_resources}")
  add_executable(MyGame MACOSX_BUNDLE
    ${game_sources} "${ios_project}/main.mm" ${ios_resources} ${ios_bundle_resources}
  )
  set_target_properties(MyGame PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${ios_project}/Axmol-Info.plist"
    XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "jp.nagohiyo.care-of-road"
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    RESOURCE "${ios_bundle_resources}"
  )
else()
  add_executable(MyGame ${game_sources} proj.linux/main.cpp)
endif()

target_include_directories(MyGame PRIVATE Classes Classes/Manager Classes/Object Classes/Scene)
target_link_libraries(MyGame axmol)

ax_setup_app_config(MyGame RUNTIME_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/bin")
if(LINUX)
  ax_get_resource_path(content_dir MyGame)
  ax_sync_target_res(MyGame LINK_TO "${content_dir}" FOLDERS "${game_resources}" SYM_LINK)
endif()
