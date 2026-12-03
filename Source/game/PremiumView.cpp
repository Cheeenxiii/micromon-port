#include "game/PremiumView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PremiumView initWithCategoryIndex:atPage:]  @ 0x001d22a0
bool PremiumView::initWithCategoryIndexAtPage(int index0, int page1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PremiumView onEnter]
// PORT-AUTO
void PremiumView::onEnter()
{
    ax::Layer::onEnter();
    if (_loadedOnce == '\0')
    {
        this->loadTitle();
        this->loadMenu();
        this->loadItemData();
        this->loadDots();
        this->loadArrowsMenu();
        this->showItemsFrom(_pageSize * _pageIndex);
        this->updateArrowAvailability();
        this->updateDots();
    }
    _loadedOnce = 1;
    return;
}

// PORT: -[PremiumView onExit]
// PORT-AUTO
void PremiumView::onExit()
{
    ax::Layer::onExit();
    auto IVar1 = GameData::sharedData();
    (IVar1)->setToBuyGold('\0');
    return;
}

// PORT: -[PremiumView loadTitle]  @ 0x001d24d4
void PremiumView::loadTitle()
{
    TODO_PORT();
}

// PORT: -[PremiumView loadMenu]  @ 0x001d2610
void PremiumView::loadMenu()
{
    TODO_PORT();
}

// PORT: -[PremiumView loadItemData]  @ 0x001d26e0
void PremiumView::loadItemData()
{
    TODO_PORT();
}

// PORT: -[PremiumView loadDots]  @ 0x001d2b68
void PremiumView::loadDots()
{
    TODO_PORT();
}

// PORT: -[PremiumView loadArrowsMenu]  @ 0x001d2e00
void PremiumView::loadArrowsMenu()
{
    TODO_PORT();
}

// PORT: -[PremiumView showItemsFrom:]  @ 0x001d3040
void PremiumView::showItemsFrom(int from0)
{
    TODO_PORT();
}

// PORT: -[PremiumView createSlotForItemIndex:at:]  @ 0x001d3160
void PremiumView::createSlotForItemIndexAt(int index0, const ax::Vec2& at1)
{
    TODO_PORT();
}

// PORT: -[PremiumView slotPressed:]  @ 0x001d3cbc
void PremiumView::slotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PremiumView yesBuySelectedItemWithDiamonds]  @ 0x001d40dc
void PremiumView::yesBuySelectedItemWithDiamonds()
{
    TODO_PORT();
}

// PORT: -[PremiumView noBuySelectedItemWithDiamonds]  @ 0x001d44fc
void PremiumView::noBuySelectedItemWithDiamonds()
{
    TODO_PORT();
}

// PORT: -[PremiumView yesBuyDiamonds]  @ 0x001d4688
void PremiumView::yesBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[PremiumView noBuyDiamonds]  @ 0x001d4770
void PremiumView::noBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[PremiumView leftArrowPressed]  @ 0x001d4840
void PremiumView::leftArrowPressed()
{
    TODO_PORT();
}

// PORT: -[PremiumView rightArrowPressed]  @ 0x001d4920
void PremiumView::rightArrowPressed()
{
    TODO_PORT();
}

// PORT: -[PremiumView updateArrowAvailability]  @ 0x001d4aa8
void PremiumView::updateArrowAvailability()
{
    TODO_PORT();
}

// PORT: -[PremiumView updateDots]  @ 0x001d4d3c
void PremiumView::updateDots()
{
    TODO_PORT();
}

// PORT: -[PremiumView categoryName]
// PORT-AUTO
std::string PremiumView::categoryName()
{
    switch (_categoryIndex)
    {
    case 0:
        return std::string("Credits");
    case 1:
        return std::string("Eggs");
    case 2:
        return std::string("Chips");
    case 3:
        return std::string("Avatars");
    case 4:
        return std::string("Pets");
    case 5:
    case 6:
        return std::string("Others");
    default:
        return std::string("");
    }
}

// PORT: -[PremiumView scene]
// PORT-AUTO
ax::Object* PremiumView::scene()
{
    auto IVar1 = this->getParent();
    return IVar1;
}

// PORT: -[PremiumView loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x001d4eb4
void PremiumView::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                                SEL_NAME selector1,
                                                                SEL_NAME selector2)
{
    TODO_PORT();
}

// PORT: -[PremiumView disable]  @ 0x001d4f88
void PremiumView::disable()
{
    TODO_PORT();
}

// PORT: -[PremiumView enable]  @ 0x001d5084
void PremiumView::enable()
{
    TODO_PORT();
}

// PORT: -[PremiumView performInappPurchaseForProductID:]  @ 0x001d5180
void PremiumView::performInappPurchaseForProductID(const std::string& id0)
{
    TODO_PORT();
}

// PORT: -[PremiumView closeInappBuyer]  @ 0x001d527c
void PremiumView::closeInappBuyer()
{
    TODO_PORT();
}

}  // namespace mm
