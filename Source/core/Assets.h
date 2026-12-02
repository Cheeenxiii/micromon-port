#pragma once
// Asset location and name resolution.
//
// The game's assets are not part of this repository. ipa2apk.py converts them
// from the user's IPA: on Android they live in the APK under assets/game/, on
// desktop in a folder given by the MICROMON_ASSETS environment variable.
// The converter strips cocos2d-iphone's "-hd" suffix, so code can load assets
// by the plain names the original game used.

#include <string>

namespace mm::assets
{
// Registers the asset folder with FileUtils. Returns false (and logs why) if
// the converted assets can't be found.
bool init();

// Resolve an audio file name as written in the original game. WAV files were
// re-encoded to OGG by the converter, so "Foo.wav" becomes "Foo.ogg".
std::string audioPath(const std::string& originalName);

bool exists(const std::string& name);
}  // namespace mm::assets
