#include "game/MLinkerProfileChanger.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
SpriteCharacter* makeCharacter(const std::string& file, const std::string& direction)
{
    return mm::create<SpriteCharacter>(
        [&](SpriteCharacter* o) { return o->initWithFileAndHorizontalMirrorAndDirection(file, true, direction); });
}

// Characters stand on their feet: the sprite and its node are both anchored at the bottom centre.
void anchorAtFeet(SpriteCharacter* character)
{
    character->setAnchorPoint(Vec2(0.5f, 0.0f));
    character->sprite()->setAnchorPoint(Vec2(0.5f, 0.0f));
}
}  // namespace

// PORT: -[MLinkerProfileChanger initWithMode:withBackgroundPosition:]  @ 0x00179dbc
bool MLinkerProfileChanger::initWithModeWithBackgroundPosition(int mode0, const ax::Vec2& position1)
{
    if (!Layer::init())
        return false;
    _mode      = mode0;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackgroundAt(position1);
    loadCharacters();
    loadArrowsMenu();
    refreshView();
    return true;
}

// PORT: -[MLinkerProfileChanger loadBackgroundAt:]  @ 0x00179eb0
void MLinkerProfileChanger::loadBackgroundAt(const ax::Vec2& at0)
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    _background   = Sprite::create("MLinkerProfileChangeBackground.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.5f));
    _background->setPosition(at0);
    addChild(_background, 0);

    auto* title =
        Sprite::create(_mode == 0 ? "MLinkerProfileChangeAvatarTitle.png" : "MLinkerProfileChangePetTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(20.0f * m, _background->getContentSize().height - 16.0f * m));
    _background->addChild(title, 1);
}

// PORT: -[MLinkerProfileChanger loadCharacters]  @ 0x0017a020
void MLinkerProfileChanger::loadCharacters()
{
    _characters.clear();
    _characterSprites.clear();
    _someSprites.clear();
    const ValueMap& player   = GameData::sharedData()->playerData();
    const ValueVector& owned = asList(at(player, _mode == 0 ? "Avatars" : "Pets"));
    _characters.insert(_characters.end(), owned.begin(), owned.end());
    const std::string current = objc::str(at(player, _mode == 0 ? "CurrentAvatar" : "CurrentPet"));

    // The index lands on the equipped character; when it isn't found it ends on the last one.
    _index = 0;
    if (!_characters.empty())
    {
        bool searching = true;
        do
        {
            const bool match = current == objc::str(at(_characters, static_cast<size_t>(_index)));
            ++_index;
            if (match)
                searching = false;
        } while (_index < static_cast<int>(_characters.size()) && searching);
    }
    _index -= 1;
    // Nothing equipped (a pet that was put away).
    if (current.empty())
        _index = -1;
}

// PORT: -[MLinkerProfileChanger loadArrowsMenu]  @ 0x0017a250
void MLinkerProfileChanger::loadArrowsMenu()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    _arrowsMenu   = Menu::create();
    _arrowsMenu->setPosition(Vec2::ZERO);
    _background->addChild(_arrowsMenu, 0);

    auto* left = MenuItemImage::create("MLinkerProfileChangeLeftArrow1.png", "MLinkerProfileChangeLeftArrow2.png",
                                       [this](ax::Object* sender) { arrowButtonPressed(sender); });
    left->setPosition(Vec2(35.0f * m, 192.0f * m));
    _arrowsMenu->addChild(left, 0);
    left->setTag(0);

    auto* right = MenuItemImage::create("MLinkerProfileChangeLeftArrow1.png", "MLinkerProfileChangeLeftArrow2.png",
                                        [this](ax::Object* sender) { arrowButtonPressed(sender); });
    right->setPosition(Vec2(238.0f * m, left->getPosition().y));
    _arrowsMenu->addChild(right, 0);
    right->setRotation(180.0f);
    right->setTag(1);
}

// PORT: -[MLinkerProfileChanger arrowButtonPressed:]  @ 0x0017a434
void MLinkerProfileChanger::arrowButtonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto* gd         = GameData::sharedData();
    const int tag    = static_cast<Node*>(pressed0)->getTag();
    auto characterAt = [&](int i) { return Value(objc::str(at(_characters, static_cast<size_t>(i)))); };
    if (tag == 1)
    {
        if (_index >= static_cast<int>(_characters.size()) - 1)
            return;
        ++_index;
        if (_mode == 1)
            gd->playerData()["CurrentPet"] = characterAt(_index);
        else if (_mode == 0)
            gd->playerData()["CurrentAvatar"] = characterAt(_index);
    }
    else if (tag == 0)
    {
        if (_index < 0)
            return;
        --_index;
        if (_mode == 1)
        {
            // Stepping before the first pet puts the pet away.
            if (_index < 0)
            {
                _index                         = -1;
                gd->playerData()["CurrentPet"] = Value(std::string());
            }
            else
            {
                gd->playerData()["CurrentPet"] = characterAt(_index);
            }
        }
        else if (_mode == 0)
        {
            // An avatar is always equipped.
            if (_index < 0)
            {
                _index = 0;
                return;
            }
            gd->playerData()["CurrentAvatar"] = characterAt(_index);
        }
    }
    else
    {
        return;
    }
    refreshView();
}

// PORT: -[MLinkerProfileChanger refreshView]  @ 0x0017a72c
void MLinkerProfileChanger::refreshView()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    for (auto* node : _characterSprites)
        node->removeFromParentAndCleanup(true);
    _characterSprites.clear();

    auto emptyLabel = [&](float x) {
        auto* label = labelWithTextAtAndSizeAndColorAndAnchor(
            "-Empty-", Vec2(x * m, 190.0f * m), _usingIPad ? 24.0f : 12.0f, Color3B::WHITE, Vec2(0.5f, 0.5f));
        label->setOpacity(0x5a);
        _background->addChild(label, 1000);
        _characterSprites.pushBack(label);
    };
    auto neighbour = [&](int i, float x) {
        auto* character =
            makeCharacter(fileNameForCharacter(objc::str(at(_characters, static_cast<size_t>(i)))), "Down");
        anchorAtFeet(character);
        character->setPosition(Vec2(x * m, 90.0f * m));
        _background->addChild(character, 100);
        _characterSprites.pushBack(character);
        character->setScale(0.6f);
    };

    if (_index >= 0)
    {
        auto* current =
            makeCharacter(fileNameForCharacter(objc::str(at(_characters, static_cast<size_t>(_index)))), "Down");
        anchorAtFeet(current);
        current->setPosition(Vec2(136.0f * m, 63.0f * m));
        _background->addChild(current, 100);
        _characterSprites.pushBack(current);
        current->setScale(0.8f);
        if (_index > 0)
            neighbour(_index - 1, 80.0f);
        else
            emptyLabel(80.0f);
    }
    else
    {
        emptyLabel(80.0f);
    }

    if (_index < static_cast<int>(_characters.size()) - 1)
        neighbour(_index + 1, 192.0f);
    else
        emptyLabel(194.0f);

    refreshPreviews();
    refreshDescription();
}

// PORT: -[MLinkerProfileChanger refreshPreviews]  @ 0x0017add4
void MLinkerProfileChanger::refreshPreviews()
{
    if (_index < 0)
        return;
    const float m          = _usingIPad ? 2.0f : 1.0f;
    const std::string file = fileNameForCharacter(objc::str(at(_characters, static_cast<size_t>(_index))));
    auto* up               = makeCharacter(file, "Up");
    auto* left             = makeCharacter(file, "Left");
    auto* down             = makeCharacter(file, "Down");
    anchorAtFeet(down);
    anchorAtFeet(left);
    anchorAtFeet(up);
    up->setPosition(Vec2(50.0f * m, -30.0f * m));
    left->setPosition(Vec2(110.0f * m, -60.0f * m));
    down->setPosition(Vec2(50.0f * m, -100.0f * m));
    _background->addChild(up, 100);
    _background->addChild(left, 100);
    _background->addChild(down, 100);
    _characterSprites.pushBack(up);
    _characterSprites.pushBack(left);
    _characterSprites.pushBack(down);
    left->changeDirection("Right");
    up->playAnimationAndForced("Walk", true);
    left->playAnimationAndForced("Run", true);
    down->playAnimationAndForced("Run", true);
}

// PORT: -[MLinkerProfileChanger refreshDescription]  @ 0x0017b16c
void MLinkerProfileChanger::refreshDescription()
{
    if (_index < 0)
        return;
    const float m    = _usingIPad ? 2.0f : 1.0f;
    const auto lines = descriptionForCharacter(objc::str(at(_characters, static_cast<size_t>(_index))));
    int y            = 0x78;
    for (const auto& line : lines)
    {
        auto* label = labelWithTextAtAndSizeAndColorAndAnchor(line, Vec2(0xa2 * m, y * m), _usingIPad ? 20.0f : 10.0f,
                                                              Color3B::WHITE, Vec2::ZERO);
        _background->addChild(label, 1000);
        _characterSprites.pushBack(label);
        y -= 0xd;
    }
}

// PORT: -[MLinkerProfileChanger fileNameForCharacter:]  @ 0x0017b2e8
std::string MLinkerProfileChanger::fileNameForCharacter(const std::string& character0)
{
    const ValueMap& group = asMap(at(GameData::sharedData()->avatarsAndPetsInfo(), _mode == 0 ? "Avatars" : "Pets"));
    return objc::str(at(asMap(at(group, character0)), "File"));
}

// PORT: -[MLinkerProfileChanger descriptionForCharacter:]  @ 0x0017b39c
std::vector<std::string> MLinkerProfileChanger::descriptionForCharacter(const std::string& character0)
{
    const ValueMap& group = asMap(at(GameData::sharedData()->avatarsAndPetsInfo(), _mode == 0 ? "Avatars" : "Pets"));
    const std::string description = objc::str(at(asMap(at(group, character0)), "Description"));
    // Words are wrapped into short lines.
    std::vector<std::string> lines(1);
    for (const auto& w : objc::componentsSeparatedByString(description, " "))
    {
        const std::string word = objc::str(w);
        if (lines.back().size() + word.size() > 10)
            lines.emplace_back();
        lines.back() += nsformat(" %@", word);
    }
    return lines;
}

// PORT: -[MLinkerProfileChanger labelWithText:at:andSize:andColor:andAnchor:]  @ 0x0017b5cc
ax::Label* MLinkerProfileChanger::labelWithTextAtAndSizeAndColorAndAnchor(const std::string& text0,
                                                                          const ax::Vec2& at1,
                                                                          float size2,
                                                                          const ax::Color3B& color3,
                                                                          const ax::Vec2& anchor4)
{
    auto* label = Label::createWithSystemFont(text0, "Arial", size2);
    label->setAnchorPoint(anchor4);
    label->setPosition(at1);
    label->setColor(color3);
    return label;
}

}  // namespace mm
