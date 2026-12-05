#include "game/AuthenticationBox.h"

#include "game/GKNexus.h"
#include "game/GameData.h"
#include "game/MicroBoards.h"

using namespace ax;

namespace mm
{
// PORT: -[AuthenticationBox init]  @ 0x000527c8
bool AuthenticationBox::init()
{
    if (!Layer::init())
        return false;
    auto* gd        = GameData::sharedData();
    _loggedPlayerID = "";

    _box = Sprite::create("AuthenticationBox.png");
    _box->setPosition(Vec2::ZERO);
    _box->setAnchorPoint(Vec2(1.0f, 0.0f));
    addChild(_box, 0);
    const Size boxSize = _box ? _box->getContentSize() : Size::ZERO;

    _rotator = Sprite::create("MiniRotator.png");
    _rotator->setPosition(Vec2(boxSize.width - (gd->ipad() ? 40.0f : 20.0f), boxSize.height * 0.5f));
    _box->addChild(_rotator, 0);
    _rotator->runAction(RepeatForever::create(RotateBy::create(0.75f, 360.0f)));

    _normalLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "-");
    _normalLabel->setPosition(Vec2(gd->ipad() ? 10.0f : 5.0f, boxSize.height * 0.5f));
    _normalLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    _normalLabel->setOpacity(255);
    _box->addChild(_normalLabel, 4);

    // PORT: the original uses the system font HiraKakuProN-W3 for aliases outside the game's own
    // character set; only the game's KKK.ttf is available.
    _specialLabel = Label::createWithTTF("-", "KKK.ttf", gd->ipad() ? 22.0f : 11.0f);
    _specialLabel->setPosition(Vec2(gd->ipad() ? 10.0f : 5.0f, boxSize.height * 0.5f));
    // Anchored on its right edge at the box's left margin, as in the original.
    _specialLabel->setAnchorPoint(Vec2(1.0f, 0.5f));
    _specialLabel->setOpacity(255);
    _box->addChild(_specialLabel, 4);
    _specialLabel->setVisible(false);

    _pointsLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "");
    _pointsLabel->setPosition(Vec2(boxSize.width - (gd->ipad() ? 20.0f : 10.0f), boxSize.height * 0.5f));
    _pointsLabel->setAnchorPoint(Vec2(1.0f, 0.5f));
    _pointsLabel->setOpacity(255);
    _box->addChild(_pointsLabel, 4);
    return true;
}

// PORT: -[AuthenticationBox reset]  @ 0x00052d1c
void AuthenticationBox::reset()
{
    _normalLabel->setString("-");
    _specialLabel->setString("-");
    _pointsLabel->setString("");
    _rotator->setVisible(true);
    _loggedPlayerID = "";
    if (!_profileRequest)
        return;
    _profileRequest->cancel();
    _profileRequest->release();
    _profileRequest = nullptr;
}

// PORT: -[AuthenticationBox check]  @ 0x00052e1c
void AuthenticationBox::check()
{
    auto* nexus = GKNexus::sharedNexus();
    if (!nexus->isLocalPlayerAuthenticated())
    {
        _normalLabel->setVisible(true);
        _specialLabel->setVisible(false);
        _normalLabel->setString("?????");
        _pointsLabel->setString("");
        _rotator->setVisible(true);
        return;
    }
    std::string alias = nexus->getLocalPlayer()->alias();
    if (_loggedPlayerID != nexus->getLocalPlayer()->playerID())
    {
        _loggedPlayerID = nexus->getLocalPlayer()->playerID();
        if (_profileRequest)
        {
            _profileRequest->cancel();
            _profileRequest->release();
            _profileRequest = nullptr;
        }
        _profileRequest = MicroBoards::getProfileForPlayerWithDelegate(_loggedPlayerID, this);
        _profileRequest->retain();
    }
    const bool normal = GameData::sharedData()->isNormalText(alias);
    _normalLabel->setVisible(normal);
    _specialLabel->setVisible(!normal);
    (normal ? _normalLabel : _specialLabel)->setString(alias);
}

// PORT: -[AuthenticationBox request:finishedWithData:]  @ 0x000530f4
void AuthenticationBox::requestFinishedWithData(WebRequest* request, const std::string& data)
{
    if (request != _profileRequest)
        return;
    _pointsLabel->setString(nsformat("%d BP", MicroBoards::parseProfileForScore(data)));
    _rotator->setVisible(false);
    GameData::sharedData()->setLatestPlayerProfileData(data);
}

// PORT: -[AuthenticationBox request:failedWithError:]  @ 0x000531cc
void AuthenticationBox::requestFailedWithError(WebRequest* request, offline::Error* error)
{
    // Empty in the original: the rotator keeps spinning.
}

// PORT: -[AuthenticationBox dealloc]  @ 0x000531d0
AuthenticationBox::~AuthenticationBox()
{
    // 1.5.1 cancels the request before releasing it, so a request still in flight can't call back a freed
    // box (1.3 only releases it). The port also clears the delegate, since its requests outlive the release.
    if (_profileRequest)
    {
        _profileRequest->cancel();
        _profileRequest->setDelegate(nullptr);
        _profileRequest->release();
    }
}

}  // namespace mm
