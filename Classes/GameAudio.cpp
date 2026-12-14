#include "GameAudio.h"

#if defined(AX_ENABLE_AUDIO) && AX_ENABLE_AUDIO
#include "audio/AudioEngine.h"
#include <string>
#endif

namespace GameAudio
{
#if defined(AX_ENABLE_AUDIO) && AX_ENABLE_AUDIO
namespace
{
int music = ax::AudioEngine::INVALID_AUDIO_ID;
std::string musicPath;
}

void playEffect(std::string_view path)
{
    ax::AudioEngine::play2d(path);
}

void playMusic(std::string_view path, bool loop)
{
    if (musicPath == path && music != ax::AudioEngine::INVALID_AUDIO_ID &&
        ax::AudioEngine::getState(music) != ax::AudioEngine::AudioState::ERROR)
    {
        ax::AudioEngine::setLoop(music, loop);
        return;
    }
    stopMusic();
    music = ax::AudioEngine::play2d(path, loop);
    musicPath = path;
}

void stopMusic()
{
    if (music != ax::AudioEngine::INVALID_AUDIO_ID)
    {
        ax::AudioEngine::stop(music);
        music = ax::AudioEngine::INVALID_AUDIO_ID;
    }
    musicPath.clear();
}

void pause()
{
    ax::AudioEngine::pauseAll();
}

void resume()
{
    ax::AudioEngine::resumeAll();
}
#else
void playEffect(std::string_view) {}
void playMusic(std::string_view, bool) {}
void stopMusic() {}
void pause() {}
void resume() {}
#endif
}
