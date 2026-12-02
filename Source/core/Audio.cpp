#include "core/Audio.h"

#include "audio/AudioEngine.h"
#include "core/Assets.h"

using namespace ax;

namespace mm
{
Audio& Audio::shared()
{
    static Audio instance;
    return instance;
}

void Audio::preloadBackgroundMusic(const std::string& file)
{
    AudioEngine::preload(assets::audioPath(file));
}

void Audio::playBackgroundMusic(const std::string& file, bool loop)
{
    if (file == _bgmFile && isBackgroundMusicPlaying())
        return;
    stopBackgroundMusic();
    _bgmFile = file;
    _bgmId   = AudioEngine::play2d(assets::audioPath(file), loop, _bgmVolume);
}

void Audio::stopBackgroundMusic()
{
    if (_bgmId != AudioEngine::INVALID_AUDIO_ID)
        AudioEngine::stop(_bgmId);
    _bgmId = AudioEngine::INVALID_AUDIO_ID;
    _bgmFile.clear();
}

void Audio::pauseBackgroundMusic()
{
    if (_bgmId != AudioEngine::INVALID_AUDIO_ID)
        AudioEngine::pause(_bgmId);
}

void Audio::resumeBackgroundMusic()
{
    if (_bgmId != AudioEngine::INVALID_AUDIO_ID)
        AudioEngine::resume(_bgmId);
}

bool Audio::isBackgroundMusicPlaying() const
{
    return _bgmId != AudioEngine::INVALID_AUDIO_ID &&
           AudioEngine::getState(_bgmId) == AudioEngine::AudioState::PLAYING;
}

int Audio::playEffect(const std::string& file, bool loop, float pitch, float pan, float gain)
{
    (void)pitch;  // AudioEngine has no per-play pitch; the original rarely changed it
    (void)pan;
    int id = AudioEngine::play2d(assets::audioPath(file), loop, gain * _effectsVolume);
    if (id != AudioEngine::INVALID_AUDIO_ID)
    {
        _effects.insert(id);
        AudioEngine::setFinishCallback(id, [this](int finished, std::string_view) { _effects.erase(finished); });
    }
    return id;
}

void Audio::stopEffect(int soundId)
{
    if (soundId != AudioEngine::INVALID_AUDIO_ID)
        AudioEngine::stop(soundId);
    _effects.erase(soundId);
}

void Audio::preloadEffect(const std::string& file)
{
    AudioEngine::preload(assets::audioPath(file));
}

void Audio::unloadEffect(const std::string& file)
{
    AudioEngine::uncache(assets::audioPath(file));
}

void Audio::stopAllEffects()
{
    auto ids = _effects;  // stopping may run finish callbacks
    for (int id : ids)
        AudioEngine::stop(id);
    _effects.clear();
}

void Audio::setBackgroundMusicVolume(float v)
{
    _bgmVolume = v;
    if (_bgmId != AudioEngine::INVALID_AUDIO_ID)
        AudioEngine::setVolume(_bgmId, v);
}
}  // namespace mm
