#include "game/NotificationManager.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[NotificationManager init]  @ 0x0018d4e4
bool NotificationManager::init()
{
    if (!ax::Layer::init())
        return false;
    _notifications.clear();
    _runningNotification = false;
    _usingIPad           = GameData::sharedData()->ipad();
    _savedSound.clear();
    return true;
}

// PORT: -[NotificationManager addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:]
// @ 0x0018d5a4
void NotificationManager::addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(
    const ax::ValueVector& lines,
    const std::string& icon,
    const std::string& sound,
    float duration,
    const std::string& background,
    const std::string& header)
{
    addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeaderWithDelay(lines, icon, sound, duration,
                                                                                      background, header, 0.01f);
}

// PORT: -[NotificationManager addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:withDelay:]
// @ 0x0018d5ec
void NotificationManager::addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeaderWithDelay(
    const ax::ValueVector& lines0,
    const std::string& icon1,
    const std::string& sound2,
    float duration3,
    const std::string& background4,
    const std::string& header5,
    float delay6)
{
    ax::ValueMap dict;
    dict["DURATION"] = ax::Value(duration3);
    dict["BG"]       = ax::Value(background4);
    dict["SOUND"]    = ax::Value(sound2);
    dict["LINES"]    = ax::Value(lines0);
    dict["ICON"]     = ax::Value(icon1);
    dict["HEADER"]   = ax::Value(header5);
    dict["DELAY"]    = ax::Value(delay6);
    _notifications.push_back(ax::Value(dict));
    if (!_runningNotification)
        executeNotification();
}

// PORT: -[NotificationManager executeNotification]  @ 0x0018d738
void NotificationManager::executeNotification()
{
    auto gd = GameData::sharedData();
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    _runningNotification = true;
    ax::ValueMap note    = _notifications.front().asValueMap();
    _notifications.erase(_notifications.begin());
    const std::string icon = at(note, "ICON").asString();
    const float delay      = at(note, "DELAY").asFloat();

    auto bg = ax::Sprite::create(at(note, "BG").asString());
    bg->setAnchorPoint(Vec2(0.0f, 0.5f));
    bg->setPosition(Vec2(winSize().width, 240.0f));
    addChild(bg, 0);

    if (!icon.empty())
    {
        auto iconSprite = ax::Sprite::create(icon);
        // iPhone offset 22 (iPad 44)
        const float pad = _usingIPad ? 44.0f : 22.0f;
        iconSprite->setPosition(Vec2(bg->getContentSize().width - iconSprite->getContentSize().width * 0.5f - pad,
                                     bg->getContentSize().height * 0.5f));
        bg->addChild(iconSprite, 0);
        const std::string lowerIcon = lowercase(icon);
        if (lowerIcon == "general_gold.png" || lowerIcon == "general_diamond.png")
        {
            // The original recomputes the same position here.
            iconSprite->setPosition(Vec2(bg->getContentSize().width - iconSprite->getContentSize().width * 0.5f - pad,
                                         bg->getContentSize().height * 0.5f));
            iconSprite->setScale(1.2f);
        }
        else
            iconSprite->setScale(0.85f);

        const char* animFmt = nullptr;
        if (lowerIcon == "em_assigned_1.png")
            animFmt = "em_assigned_%d.png";
        else if (lowerIcon == "em_completed_1.png")
            animFmt = "em_completed_%d.png";
        if (animFmt)
        {
            ax::Vector<ax::SpriteFrame*> frames;
            for (int i = 1; i != 4; ++i)
            {
                auto tex = ax::Sprite::create(nsformat(animFmt, i))->getTexture();
                auto sz  = tex->getContentSize();
                frames.pushBack(ax::SpriteFrame::createWithTexture(tex, ax::Rect(0, 0, sz.width, sz.height)));
            }
            iconSprite->runAction(
                ax::RepeatForever::create(ax::Animate::create(ax::Animation::createWithSpriteFrames(frames, 0.2f))));
        }
    }

    const ax::ValueVector& lines = asList(at(note, "LINES"));
    for (size_t i = 0; i < lines.size(); ++i)
    {
        auto label = ax::Label::createWithBMFont("KarnivoreBlack17WhiteOutline.fnt", lines[i].asString());
        label->setAnchorPoint(Vec2(0.5f, 0.5f));
        label->setPosition(Vec2(bg->getContentSize().width * 0.5f, bg->getContentSize().height * 0.5f));
        bg->addChild(label, 0);
    }

    // The original ignores a missing/empty sound by falling back to the achievement sound.
    if (at(note, "SOUND").asString().empty())
        _savedSound = "AchievementSound.wav";
    else
        _savedSound = at(note, "SOUND").asString();
    schedule([this](float) { playSavedSound(); }, delay, "playSavedSound");

    // iPhone offset 50 (iPad 100)
    bg->setPosition(Vec2(winSize().width * 0.5f, winSize().height - (_usingIPad ? 100.0f : 50.0f)));
    bg->setScaleX(0.05f);
    bg->setScaleY(0.05f);
    bg->setAnchorPoint(Vec2(0.5f, 0.5f));
    bg->setVisible(false);
    bg->runAction(ax::Sequence::create(
        ax::DelayTime::create(delay), ax::CallFuncN::create([this](ax::Node* n) { toggleVisibility(n); }),
        ax::ScaleTo::create(0.12f, 1.0f, 0.05f), ax::ScaleTo::create(0.07f, 1.0f, 1.0f),
        ax::DelayTime::create(at(note, "DURATION").asFloat()),
        ax::CallFuncN::create([this](ax::Node* n) { fadeOutNotification(n); }), ax::DelayTime::create(0.2f),
        ax::CallFuncN::create([this](ax::Node* n) { notificationDone(n); }), nullptr));
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}

// PORT: -[NotificationManager playSavedSound]  @ 0x0018e4a0
void NotificationManager::playSavedSound()
{
    unschedule("playSavedSound");
    if (!_savedSound.empty())
        Audio::shared().playEffect(_savedSound);
}

// PORT: -[NotificationManager toggleVisibility:]  @ 0x0018e5a4
void NotificationManager::toggleVisibility(ax::Node* node)
{
    node->setVisible(!node->isVisible());
}

// PORT: -[NotificationManager fadeOutNotification:]  @ 0x0018e5dc
void NotificationManager::fadeOutNotification(ax::Node* notification)
{
    notification->runAction(ax::FadeOut::create(0.2f));
    for (auto child : notification->getChildren())
        child->runAction(ax::FadeOut::create(0.35f));
}

// PORT: -[NotificationManager setPaddingForLabel:to:]  @ 0x0018e6f4
void NotificationManager::setPaddingForLabelTo(ax::Node* label, float to)
{
    // Quirk kept: the original takes the label node (not a string) and offsets each
    // child's x by the previous child's x plus the padding.
    auto& children = label->getChildren();
    auto prev      = children.at(0);
    for (ssize_t i = 1; i < children.size(); ++i)
    {
        auto cur = children.at(i);
        cur->setPosition(Vec2(prev->getPosition().x + to, cur->getPosition().y));
        prev = cur;
    }
}

// PORT: -[NotificationManager notificationDone:]  @ 0x0018e814
void NotificationManager::notificationDone(ax::Node* node)
{
    node->removeFromParentAndCleanup(true);
    if (_notifications.empty())
    {
        _runningNotification = false;
        return;
    }
    executeNotification();
}

// PORT: -[NotificationManager clearAllNotifications]  @ 0x0018e878
void NotificationManager::clearAllNotifications()
{
    _runningNotification = false;
    objc::removeAllObjects(_notifications);
    removeAllChildrenWithCleanup(true);
}

}  // namespace mm
