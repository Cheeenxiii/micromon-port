#include "game/DialogManager.h"

#include "game/DialogCommunicator.h"
#include "game/GameData.h"
#include "game/GradualMessageBox.h"
#include "game/ProfileCreation.h"
#include "game/StoryTeller.h"

#include <typeinfo>

using namespace ax;

namespace mm
{
namespace
{
// [NSString length] (UTF-16 code units).
int nsLength(const std::string& s)
{
    std::u16string u;
    StringUtils::UTF8ToUTF16(s, u);
    return static_cast<int>(u.size());
}

// The word-wrapping loop shared by both displayDialog methods:
//   lines = [NSMutableArray arrayWithObject:@""];
//   for (paragraph in [text componentsSeparatedByString:@"<br>"]) {
//     for (word in [paragraph componentsSeparatedByString:@" "]) {
//       if (limit < [lines.lastObject length] + [word length]) [lines addObject:@""];
//       [lines replaceObjectAtIndex:count-1 withObject:[NSString stringWithFormat:@"%@ %@", last, word]];
//     }
//     [lines addObject:@""];
//   }
// Quirk kept: every line starts with a space and a trailing empty line follows each paragraph.
ValueVector wrapLines(const std::string& text, int limit)
{
    ValueVector lines{Value("")};
    for (const std::string& paragraph : split(text, "<br>"))
    {
        for (const std::string& word : split(paragraph, " "))
        {
            if (limit < nsLength(word) + nsLength(lines.back().asString()))
                lines.push_back(Value(""));
            const std::string last = lines.back().asString();
            lines.back()           = Value(nsformat("%@ %@", last, word));
        }
        lines.push_back(Value(""));
    }
    return lines;
}

int itemAmount(const char* item)
{
    return at(asMap(at(GameData::sharedData()->itemsData(), item)), "Amount").asInt();
}
}  // namespace

DialogManager::~DialogManager()
{
    AX_SAFE_RELEASE(_dialog);
}

// PORT: -[DialogManager init]  @ 0x000bbec0
bool DialogManager::init()
{
    if (!ax::Node::init())
        return false;
    _communicator = mm::create<DialogCommunicator>();
    _communicator->setPosition(Vec2::ZERO);
    addChild(_communicator, 10000);
    setNewDialogIncoming(true);
    return true;
}

// PORT: -[DialogManager clearCommunicator]  @ 0x000bbf6c
void DialogManager::clearCommunicator()
{
    _communicator->setPortrait("");
}

// PORT: -[DialogManager displayDialogWithText:andPosition:andPortrait:andName:andPortraitDirection:]  @ 0x000bbf94
void DialogManager::displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
    const std::string& text0,
    const std::string& position1,
    const std::string& portrait2,
    const std::string& name3,
    const std::string& direction4)
{
    clearExistingDialogs();
    _communicator->setPortrait(portrait2);
    GradualMessageBox* dialog = mm::create<GradualMessageBox>([&](GradualMessageBox* o) {
        return o->initAtPositionAndPortraitAndPortraitDirection(position1, portrait2, direction4);
    });
    AX_SAFE_RETAIN(dialog);
    AX_SAFE_RELEASE(_dialog);
    _dialog = dialog;

    GameData* gd     = GameData::sharedData();
    std::string text = lowercase(text0);
    text             = replaceAll(text, "’", "'");
    text             = replaceAll(text, "micromons", "micromon");
    text             = replaceAll(text, "[player]", at(gd->playerData(), "Name").asString());
    text             = replaceAll(text, "[flowers]", nsformat("%d", itemAmount("Rainbow Flower")));
    text             = replaceAll(text, "[flowersneeded]", nsformat("%d", 4 - itemAmount("Rainbow Flower")));
    text             = replaceAll(text, "[pebbles]", nsformat("%d", itemAmount("Gold Pebble")));
    text             = replaceAll(text, "[pebblesneeded]", nsformat("%d", 4 - itemAmount("Gold Pebble")));

    int limit;
    Node* parent = getParent();
    if (parent && typeid(*parent) == typeid(ProfileCreation))
        limit = 29;
    else
        limit = GameData::sharedData()->iphone5() ? 58 : 50;
    const ValueVector lines = wrapLines(text, limit);

    _dialog->setText(lines);
    _dialog->setPosition(Vec2::ZERO);
    addChild(_dialog, 0);
    if (!name3.empty())  // name != nil
        _dialog->setName(uppercase(name3));

    if (newDialogIncoming())
    {
        if (!GameData::sharedData()->hideDialogBackground())
        {
            parent = getParent();
            if (!(parent && typeid(*parent) == typeid(StoryTeller)))
            {
                if (Sprite* bg = _dialog->getBG())
                {
                    bg->setScale(0.9f);
                    bg->setOpacity(0);
                    bg->runAction(ScaleTo::create(0.1f, 1.0f));
                    bg->runAction(FadeIn::create(0.1f));
                }
            }
        }
    }
}

// PORT: -[DialogManager displayDialogWithText:andPosition:andPortrait:andName:andPreloaded:]  @ 0x000bc72c
void DialogManager::displayDialogWithTextAndPositionAndPortraitAndNameAndPreloaded(const std::string& text0,
                                                                                   const std::string& position1,
                                                                                   const std::string& portrait2,
                                                                                   const std::string& name3,
                                                                                   const std::string& preloaded4)
{
    // Never called in the game. The original sends -initAtPosition:andPortrait:,
    // which GradualMessageBox doesn't implement (it would raise). The 3-argument
    // init ignores the direction anyway, so it is used here with an empty one.
    clearExistingDialogs();
    _communicator->setPortrait(portrait2);
    GradualMessageBox* dialog = mm::create<GradualMessageBox>([&](GradualMessageBox* o) {
        return o->initAtPositionAndPortraitAndPortraitDirection(position1, portrait2, std::string());
    });
    AX_SAFE_RETAIN(dialog);
    AX_SAFE_RELEASE(_dialog);
    _dialog = dialog;

    // Unlike the other variant: no lowercasing, only [player] is replaced, no iphone5 limit.
    const std::string text = replaceAll(text0, "[player]", at(GameData::sharedData()->playerData(), "Name").asString());
    Node* parent           = getParent();
    const int limit        = (parent && typeid(*parent) == typeid(ProfileCreation)) ? 29 : 50;
    const ValueVector lines = wrapLines(text, limit);

    addChild(_dialog, 0);
    _dialog->setText(lines);
    _dialog->setPreloaded(preloaded4);
    _dialog->setPosition(Vec2::ZERO);
    if (!name3.empty())  // name != nil
        _dialog->setName(name3);
    _dialog->write();
}

// PORT: -[DialogManager clearExistingDialogs]  @ 0x000bcb60
void DialogManager::clearExistingDialogs()
{
    if (!_dialog || !getChildren().contains(_dialog))
        return;
    removeChild(_dialog, true);
}

// PORT: -[DialogManager isActive]  @ 0x000bcbb8
bool DialogManager::isActive()
{
    return _dialog && getChildren().contains(_dialog);
}

// PORT: -[DialogManager isDialogActive]  @ 0x000bcbf8
bool DialogManager::isDialogActive()
{
    if (!_dialog)
        return false;
    return _dialog->active();
}

}  // namespace mm
