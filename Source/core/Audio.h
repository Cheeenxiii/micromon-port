#pragma once
// Replacement for CocosDenshion's SimpleAudioEngine, keeping its API so
// translated calls read the same:
//   [[SimpleAudioEngine sharedEngine] playEffect:@"Hit.wav"]
//   -> mm::Audio::shared().playEffect("Hit.wav")
// File names are the original ones; .wav is mapped to the converted .ogg.

#include <string>
#include <unordered_set>

namespace mm
{
class Audio
{
public:
    static Audio& shared();

    void preloadBackgroundMusic(const std::string& file);
    void playBackgroundMusic(const std::string& file, bool loop = true);
    void stopBackgroundMusic();
    void pauseBackgroundMusic();
    void resumeBackgroundMusic();
    bool isBackgroundMusicPlaying() const;
    const std::string& currentBackgroundMusic() const { return _bgmFile; }

    // Returns a sound id (AudioEngine id), -1 on failure.
    int playEffect(const std::string& file, bool loop = false, float pitch = 1.0f, float pan = 0.0f,
                   float gain = 1.0f);
    void stopEffect(int soundId);
    void preloadEffect(const std::string& file);
    void unloadEffect(const std::string& file);
    void stopAllEffects();

    void setBackgroundMusicVolume(float v);
    float backgroundMusicVolume() const { return _bgmVolume; }
    void setEffectsVolume(float v) { _effectsVolume = v; }
    float effectsVolume() const { return _effectsVolume; }

private:
    std::unordered_set<int> _effects;
    int _bgmId = -1;
    std::string _bgmFile;
    float _bgmVolume     = 1.0f;
    float _effectsVolume = 1.0f;
};
}  // namespace mm
