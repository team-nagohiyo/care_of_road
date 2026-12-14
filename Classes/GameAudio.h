#pragma once

#include <string_view>

namespace GameAudio
{
void playEffect(std::string_view path);
void playMusic(std::string_view path, bool loop = true);
void stopMusic();
void pause();
void resume();
}
