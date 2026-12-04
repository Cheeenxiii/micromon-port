#include "game/MLinkerDatabaseInfoDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 6)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    else if (n == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[MLinkerDatabaseInfoDialog initWithMicromonName:]  @ 0x0017d194
bool MLinkerDatabaseInfoDialog::initWithMicromonName(const std::string& name0)
{
    if (!Layer::init())
        return false;
    _name      = name0;
    _usingIPad = GameData::sharedData()->ipad();
    loadBlackScreen();
    loadBackground();
    loadInfo();
    loadBackButton();
    return true;
}

// PORT: -[MLinkerDatabaseInfoDialog loadBlackScreen]  @ 0x0017d25c
void MLinkerDatabaseInfoDialog::loadBlackScreen()
{
    if (GameData::sharedData()->lowQualityMode())
        setAlphaFormat(6);
    auto* black = Sprite::create("MLinkerDatabaseInfoBlackScreen.png");
    if (GameData::sharedData()->lowQualityMode())
        setAlphaFormat(7);
    black->setPosition(Vec2::ZERO);
    addChild(black, 0);
}

// PORT: -[MLinkerDatabaseInfoDialog loadBackground]  @ 0x0017d34c
void MLinkerDatabaseInfoDialog::loadBackground()
{
    _background = Sprite::create("MLinkerDatabaseInfoBG2.png");
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 1);
}

// PORT: -[MLinkerDatabaseInfoDialog loadInfo]  @ 0x0017d3c4
void MLinkerDatabaseInfoDialog::loadInfo()
{
    auto* gd            = GameData::sharedData();
    const float m       = _usingIPad ? 2.0f : 1.0f;
    const ValueMap& mon = asMap(at(gd->mobimon(), _name));

    // Dex number.
    auto* number = Label::createWithBMFont("Karnivore24.fnt", numberString());
    number->setAnchorPoint(Vec2::ZERO);
    number->setPosition(Vec2(0x91 * m, 0xd6 * m));
    _background->addChild(number, 0);

    // Name and element.
    auto* nameLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", _name);
    nameLabel->setAnchorPoint(Vec2::ZERO);
    nameLabel->setPosition(Vec2(0xb5 * m, 0xc4 * m));
    _background->addChild(nameLabel, 0);
    nameLabel->setScale(0.75f);

    auto* element = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(mon, "Element")));
    element->setAnchorPoint(Vec2::ZERO);
    element->setPosition(Vec2(0xb5 * m, 0xb0 * m));
    _background->addChild(element, 0);
    element->setScale(0.75f);

    // Areas where it lives, one line each.
    const ValueVector& areas = asList(at(mon, "Area"));
    int y                    = 0x9e;
    for (size_t i = 0; i < areas.size(); ++i)
    {
        auto* area = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(areas, i)));
        area->setAnchorPoint(Vec2::ZERO);
        area->setPosition(Vec2(0xb5 * m, y * m));
        _background->addChild(area, 0);
        area->setScale(0.55f);
        y -= 0xf;
    }

    // Evolution stage.
    auto* stage = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(mon, "Stage"))));
    stage->setAnchorPoint(Vec2::ZERO);
    stage->setPosition(Vec2(0xbc * m, 0x88 * m));
    _background->addChild(stage, 0);

    // The description is wrapped into lines of about 48 characters.
    const ValueVector words = objc::componentsSeparatedByString(objc::str(at(mon, "Description")), " ");
    std::vector<std::string> lines(1);
    for (const auto& w : words)
    {
        const std::string word = objc::str(w);
        if (lines.back().size() + word.size() > 0x2f)
            lines.emplace_back();
        lines.back() += nsformat(" %@", word);
    }
    int lineY = 0x52;
    for (const auto& line : lines)
    {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", line);
        label->setAnchorPoint(Vec2::ZERO);
        label->setScale(0.6f);
        label->setPosition(Vec2(0x17 * m, lineY * m));
        _background->addChild(label, 0);
        lineY -= 10;
    }

    // A level 1 specimen. The monster node keeps pointing at its data, so the data lives in this dialog.
    _monsterData  = gd->generateDataForMicromonWithLevelAndGrowthRate(_name, 1, 0);
    auto* monster = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(_monsterData, "Front"); });
    if (!monster)
        return;
    if (!gd->ultraLowQualityMode())
    {
        monster->sprite()->setAnchorPoint(Vec2(0.5f, 0.0f));
        monster->sprite()->setScale(0.58f);
        monster->playIdleAnimation();
        const float p = _usingIPad ? 140.0f : 70.0f;
        monster->sprite()->setPosition(Vec2(p, p));
    }
    else
    {
        // No sprite sheets in this mode: the still sprite bobs in place.
        monster->sprite()->stopAllActions();
        monster->sprite()->setScale(0.58f);
        monster->sprite()->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.5f, 0.58f, 0.62f), ScaleTo::create(0.8f, 0.58f, 0.58f), nullptr)));
        const float bob = _usingIPad ? 4.0f : 2.0f;
        monster->sprite()->runAction(RepeatForever::create(
            Sequence::create(MoveBy::create(0.5f, Vec2(0.0f, bob)), MoveBy::create(0.8f, Vec2(0.0f, -bob)), nullptr)));
        monster->sprite()->setPosition(Vec2(0x4b * m, 160.0f * m));
    }
    _background->addChild(monster, 0);

    // The specimen stands on its platform spot, which is given in 4-inch iPhone coordinates.
    const std::string platform = objc::str(at(monster->getCoreData(), "PlatformPosition"));
    if (!platform.empty())
    {
        const ValueVector parts = objc::componentsSeparatedByString(platform, ",");
        const float px          = objc::floatValue(at(parts, 0)) * m;
        const float py          = objc::floatValue(at(parts, 1)) * m;
        const float halfWidth   = winSize().width * 0.5f;
        Vec2 pos;
        if (gd->iphone5())
            pos = Vec2(px + halfWidth - 0x177 * m, py - 0x78 * m);
        else if (!_usingIPad)
            pos = Vec2(px + halfWidth - 335.0f, py - 110.0f);
        else
            pos = Vec2(px + halfWidth - 695.0f, py - 240.0f);
        monster->setPosition(pos);
    }
}

// PORT: -[MLinkerDatabaseInfoDialog loadBackButton]  @ 0x0017e000
void MLinkerDatabaseInfoDialog::loadBackButton()
{
    auto* back      = MenuItemImage::create("MLinkerDatabaseInfoBack1.png", "MLinkerDatabaseInfoBack2.png",
                                            [this](ax::Object*) { this->back(); });
    const Size size = _background ? _background->getContentSize() : Size::ZERO;
    back->setPosition(Vec2(size.width, size.height - (_usingIPad ? 50.0f : 25.0f)));
    auto* menu = Menu::create(back, nullptr);
    menu->setPosition(Vec2::ZERO);
    _background->addChild(menu, 1000);
}

// PORT: -[MLinkerDatabaseInfoDialog numberString]  @ 0x0017e140
std::string MLinkerDatabaseInfoDialog::numberString()
{
    // The dex number is the position of the monster in the master order.
    const ValueVector& order = asList(at(GameData::sharedData()->mobimon(), "MICROMON_ORDER"));
    int index                = 0;
    for (const auto& entry : order)
    {
        if (objc::str(entry) == _name)
            break;
        ++index;
    }
    std::string pad = "00";
    if (index > 8)
    {
        pad = "0";
        if (index > 0x62)
            pad = "";
    }
    return nsformat("MCR-%@%d", pad, index + 1);
}

// PORT: -[MLinkerDatabaseInfoDialog back]  @ 0x0017e300
void MLinkerDatabaseInfoDialog::back()
{
    Audio::shared().playEffect("UI Back.wav");
    // Both screens that show this dialog close it themselves.
    if (auto* database = dynamic_cast<MLinkerDatabase*>(getParent()))
        database->closeInfoDialog();
    else if (auto* album = dynamic_cast<Album*>(getParent()))
        album->closeInfoDialog();
}

}  // namespace mm
