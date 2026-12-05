#include "game/ManualMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ManualMenu initWithType:]  @ 0x001def1c
bool ManualMenu::initWithType(int type0)
{
    if (!ax::Layer::init())
        return false;
    _type      = type0;
    _usingIPad = GameData::sharedData()->ipad();
    loadMenu();
    return true;
}

// PORT: -[ManualMenu loadMenu]  @ 0x001defac
void ManualMenu::loadMenu()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    if (_menu)
    {
        _menu->removeFromParentAndCleanup(true);
        _menu = nullptr;
    }

    std::vector<std::string> names;
    switch (_type)
    {
    case 0:
        names = {"MainGeneral", "MainBattle", "MainMicromon", "MainTools", "MainShopsWheel", "MainOther"};
        break;
    case 1:
        names = {"GeneralBlackRoot", "GeneralChaos",   "GeneralGrowtown",
                 "GeneralLegion",    "GeneralPixekai", "GeneralSRanked"};
        break;
    case 2:
        names = {"BattleBattlegrounds", "BattleLoot", "BattleSkills", "BattleSpeed", "BattleStatus", "BattleTypes"};
        break;
    case 3:
        names = {"MicromonCapture", "MicromonGrowthRate", "MicromonElements", "MicromonDenn", "MicromonRareness"};
        break;
    case 4:
        names = {"ToolsInventory", "ToolsMLinker", "ToolsNavigation", "ToolsData"};
        break;
    case 5:
        names = {"OtherSecretAreas", "OtherSecrets"};
        break;
    default:
        break;
    }

    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);

    // Two buttons per row.
    int column = 0;
    int row    = 0;
    for (int i = 0; i < static_cast<int>(names.size()); ++i)
    {
        auto* item =
            MenuItemImage::create(nsformat("ManualMenu%@1.png", names[i]), nsformat("ManualMenu%@2.png", names[i]),
                                  [this](ax::Object* sender) { buttonPressed(sender); });
        int x;
        int y;
        if (gd->iphone5())
        {
            x = column * 245 + 160;
            y = row * -75 + 230;
        }
        else if (_usingIPad)
        {
            x = column * 490 + 265;
            y = row * -150 + 520;
        }
        else
        {
            x = column * 232 + 125;
            y = row * -75 + 230;
        }
        item->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
        _menu->addChild(item, 0);
        item->setTag(i);
        if (column > 0)
        {
            ++row;
            column = 0;
        }
        else
        {
            ++column;
        }
    }
    addChild(_menu, 0);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[ManualMenu buttonPressed:]  @ 0x001df508
void ManualMenu::buttonPressed(ax::Object* pressed0)
{
    int tag = static_cast<ax::Node*>(pressed0)->getTag();
    static_cast<ManualScene*>(getParent())->manualMenuButtonPressed(tag);
}

// PORT: -[ManualMenu getType]  @ 0x001df54c
int ManualMenu::getType()
{
    return _type;
}

}  // namespace mm
