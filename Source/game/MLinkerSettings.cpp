#include "game/MLinkerSettings.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
MLinkerSettings::~MLinkerSettings()
{
    Audio::shared().unloadEffect("JoystickOpenSound.mp3");
}

// PORT: -[MLinkerSettings init]  @ 0x0017e3b8
bool MLinkerSettings::init()
{
    if (!ax::Layer::init())
        return false;
    Audio::shared().preloadEffect("JoystickOpenSound.mp3");
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadBars();
    loadDots();
    loadButtons();
    return true;
}

// PORT: -[MLinkerSettings onEnter]  @ 0x0017e4c0
void MLinkerSettings::onEnter()
{
    ax::Layer::onEnter();
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
        linker->setComment("Settings menu.");
}

// PORT: -[MLinkerSettings loadBackground]  @ 0x0017e51c
void MLinkerSettings::loadBackground()
{
    const Size ws = winSize();
    _background   = Sprite::create("General_MLinkerDialog.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.5f));
    _background->setPosition(Vec2(ws.width, ws.height * 0.5f - (_usingIPad ? 6.0f : 3.0f)));
    addChild(_background, 0);

    auto* title = Sprite::create("MLinkerSettingsTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(
        Vec2(_usingIPad ? 30.0f : 15.0f, _background->getContentSize().height - (_usingIPad ? 20.0f : 10.0f)));
    _background->addChild(title, 0);
}

// PORT: -[MLinkerSettings loadBars]  @ 0x0017e708
void MLinkerSettings::loadBars()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    _soundBar     = Sprite::create("MLinkerSettingsBar.png");
    _soundBar->setPosition(Vec2(137.0f * k, 180.0f * k));
    _background->addChild(_soundBar, 0);

    _musicBar = Sprite::create("MLinkerSettingsBar.png");
    _musicBar->setPosition(Vec2(137.0f * k, 100.0f * k));
    _background->addChild(_musicBar, 0);

    // Titles sit at the top centre of each bar.
    const float inset = _usingIPad ? 10.0f : 5.0f;
    auto* music       = Sprite::create("MLinkerSettingsMusic.png");
    music->setPosition(Vec2(_musicBar->getContentSize().width * 0.5f,
                            _musicBar->getContentSize().height - music->getContentSize().height * 0.5f - inset));
    _musicBar->addChild(music, 0);

    auto* sound = Sprite::create("MLinkerSettingsSound.png");
    sound->setPosition(Vec2(_soundBar->getContentSize().width * 0.5f,
                            _soundBar->getContentSize().height - sound->getContentSize().height * 0.5f - inset));
    _soundBar->addChild(sound, 0);

    auto* vibration = Sprite::create("MLinkerSettingsVibrationTitle.png");
    vibration->setAnchorPoint(Vec2(1.0f, 0.0f));
    vibration->setPosition(Vec2(102.0f * k, 32.0f * k));
    _background->addChild(vibration, 0);
}

// PORT: -[MLinkerSettings loadDots]  @ 0x0017eab0
void MLinkerSettings::loadDots()
{
    _soundDots.clear();
    _musicDots.clear();
    auto* gd          = GameData::sharedData();
    const int music   = objc::intValue(at(gd->playerData(), "MusicVolume"));
    const int sound   = objc::intValue(at(gd->playerData(), "SoundVolume"));
    const float k     = _usingIPad ? 2.0f : 1.0f;
    const float half  = k * 0.5f;
    const double base = _usingIPad ? 123.0 : 61.5;
    // Each dot shades one step further: green for sound, blue for music.
    Color3B soundColor(0, 0x32, 0);
    Color3B musicColor(0x23, 0x23, 0x46);
    for (int i = 0; i < 10; ++i)
    {
        auto* soundDot = Sprite::create("MLinkerSettingsVolumeBar.png");
        auto* musicDot = Sprite::create("MLinkerSettingsVolumeBar.png");
        musicDot->setAnchorPoint(Vec2::ZERO);
        soundDot->setAnchorPoint(Vec2::ZERO);
        _soundBar->addChild(soundDot, 0);
        _musicBar->addChild(musicDot, 0);
        _soundDots.pushBack(soundDot);
        _musicDots.pushBack(musicDot);

        const float x = (float)(base + (float)((float)i * (soundDot->getContentSize().width + 3.0f * k)));
        const float y = 16.0f * k;
        musicDot->setPosition(Vec2(x, y));
        soundDot->setPosition(Vec2(x, y));
        musicDot->setVisible(i < music);
        soundDot->setVisible(i < sound);
        soundDot->setColor(soundColor);
        musicDot->setColor(musicColor);

        // The first and last dots are nudged slightly (pixel alignment against the bar's rounded ends).
        float dx = 0.0f;
        float dy = 0.0f;
        switch (i)
        {
        case 0:
            dx = -half;
            dy = half;
            break;
        case 1:
        case 2:
            dx = -k;
            dy = half;
            break;
        case 7:
        case 8:
            dx = half;
            break;
        case 9:
            dx = k;
            break;
        default:
            break;
        }
        soundDot->setPosition(Vec2(soundDot->getPosition().x + dx, soundDot->getPosition().y + dy));
        musicDot->setPosition(Vec2(musicDot->getPosition().x + dx, musicDot->getPosition().y + dy));

        soundColor.g += 0x14;
        musicColor.b += 0x12;
    }
}

// PORT: -[MLinkerSettings loadButtons]  @ 0x0017f3e8
void MLinkerSettings::loadButtons()
{
    const char* normal   = "MLinkerSettingsVolumeLeft1.png";
    const char* selected = "MLinkerSettingsVolumeLeft2.png";
    auto* soundLeftItem  = MenuItemImage::create(normal, selected, [this](ax::Object*) { soundLeft(); });
    auto* soundRightItem = MenuItemImage::create(normal, selected, [this](ax::Object*) { soundRight(); });
    auto* musicLeftItem  = MenuItemImage::create(normal, selected, [this](ax::Object*) { musicLeft(); });
    auto* musicRightItem = MenuItemImage::create(normal, selected, [this](ax::Object*) { musicRight(); });
    // The right arrows reuse the left arrow art, turned around.
    musicRightItem->setRotation(180.0f);
    soundRightItem->setRotation(180.0f);

    _soundMenu = Menu::create(soundLeftItem, soundRightItem, nullptr);
    _musicMenu = Menu::create(musicLeftItem, musicRightItem, nullptr);
    _soundBar->addChild(_soundMenu);
    _musicBar->addChild(_musicMenu);
    _soundMenu->setPosition(Vec2::ZERO);
    _musicMenu->setPosition(Vec2::ZERO);

    const Size arrow = soundLeftItem->getContentSize();
    musicLeftItem->setPosition(Vec2(arrow.width * 0.5f, arrow.height * 0.5f));
    soundLeftItem->setPosition(Vec2(arrow.width * 0.5f, arrow.height * 0.5f));

    const double rise         = _usingIPad ? 3.66 : 1.83;
    const Size soundRightSize = soundRightItem->getContentSize();
    soundRightItem->setPosition(Vec2(_soundBar->getContentSize().width - soundRightSize.width * 0.5f,
                                     (float)(soundRightSize.height * 0.5f + rise)));
    const Size musicRightSize = musicRightItem->getContentSize();
    musicRightItem->setPosition(Vec2(_musicBar->getContentSize().width - musicRightSize.width * 0.5f,
                                     (float)(musicRightSize.height * 0.5f + rise)));

    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* box     = MenuItemImage::create("MLinkerSettingsVibrationBox1.png", "MLinkerSettingsVibrationBox2.png",
                                          [this](ax::Object*) { vibrationBoxPressed(); });
    box->setPosition(Vec2(117.0f * k, 37.0f * k));
    _vibrationMenu = Menu::create(box, nullptr);
    _vibrationMenu->setPosition(Vec2::ZERO);
    _background->addChild(_vibrationMenu, 0);

    _vibrationCheck = Sprite::create("MLinkerSettingsVibrationCheck.png");
    _vibrationCheck->setPosition(Vec2(box->getContentSize().width * 0.5f, box->getContentSize().height * 0.5f));
    box->addChild(_vibrationCheck, 0);
    _vibrationCheck->setVisible(objc::boolValue(at(GameData::sharedData()->playerData(), "Vibration")));
}

// PORT: -[MLinkerSettings soundLeft]  @ 0x0017f9b0
void MLinkerSettings::soundLeft()
{
    Audio::shared().playEffect("UI Back.wav");
    auto& player     = GameData::sharedData()->playerData();
    const int volume = objc::intValue(at(player, "SoundVolume"));
    if (volume < 1)
        return;
    player["SoundVolume"] = Value(volume - 1);
    GameData::sharedData()->refreshSoundVolume();
    if (auto* dot = lastVisibleDotFromArray(_soundDots))
        dot->setVisible(false);
}

// PORT: -[MLinkerSettings soundRight]  @ 0x0017fb2c
void MLinkerSettings::soundRight()
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto& player     = GameData::sharedData()->playerData();
    const int volume = objc::intValue(at(player, "SoundVolume"));
    if (volume < 10)
    {
        player["SoundVolume"] = Value(volume + 1);
        GameData::sharedData()->refreshSoundVolume();
        if (auto* dot = firstInvisibleDotFromArray(_soundDots))
            dot->setVisible(true);
    }
}

// PORT: -[MLinkerSettings musicLeft]  @ 0x0017fca8
void MLinkerSettings::musicLeft()
{
    Audio::shared().playEffect("UI Back.wav");
    auto& player     = GameData::sharedData()->playerData();
    const int volume = objc::intValue(at(player, "MusicVolume"));
    if (volume < 1)
        return;
    player["MusicVolume"] = Value(volume - 1);
    GameData::sharedData()->refreshMusicVolume();
    if (auto* dot = lastVisibleDotFromArray(_musicDots))
        dot->setVisible(false);
}

// PORT: -[MLinkerSettings musicRight]  @ 0x0017fe24
void MLinkerSettings::musicRight()
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto& player     = GameData::sharedData()->playerData();
    const int volume = objc::intValue(at(player, "MusicVolume"));
    if (volume < 10)
    {
        player["MusicVolume"] = Value(volume + 1);
        GameData::sharedData()->refreshMusicVolume();
        if (auto* dot = firstInvisibleDotFromArray(_musicDots))
            dot->setVisible(true);
    }
}

// PORT: -[MLinkerSettings vibrationBoxPressed]  @ 0x0017ffa0
void MLinkerSettings::vibrationBoxPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto& player        = GameData::sharedData()->playerData();
    const bool wasOn    = objc::boolValue(at(player, "Vibration"));
    player["Vibration"] = Value(!wasOn);
    _vibrationCheck->setVisible(!wasOn);
    // Turning it on buzzes once as a preview.
    if (!wasOn)
        Device::vibrate(0.4f);  // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
}

// PORT: -[MLinkerSettings lastVisibleDotFromArray:]  @ 0x001800d4
ax::Sprite* MLinkerSettings::lastVisibleDotFromArray(const ax::Vector<ax::Sprite*>& array0)
{
    Sprite* last = nullptr;
    for (auto* dot : array0)
    {
        if (dot->isVisible())
            last = dot;
    }
    return last;
}

// PORT: -[MLinkerSettings firstInvisibleDotFromArray:]  @ 0x0018019c
ax::Sprite* MLinkerSettings::firstInvisibleDotFromArray(const ax::Vector<ax::Sprite*>& array0)
{
    for (auto* dot : array0)
    {
        if (!dot->isVisible())
            return dot;
    }
    return nullptr;
}

}  // namespace mm
