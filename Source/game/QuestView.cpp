#include "game/QuestView.h"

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

// Distance the list (and the cursor) moves for one slot: slot height plus the gap, truncated to whole points.
float slotAdvance(Menu* menu, bool ipad)
{
    float h = 0.0f;
    if (menu && !menu->getChildren().empty())
        h = menu->getChildren().at(0)->getContentSize().height;
    return static_cast<float>(static_cast<int>(h + (ipad ? 10.0f : 5.0f)));
}
}  // namespace

// PORT: -[QuestView initWithQuests:]  @ 0x001378e0
bool QuestView::initWithQuests(const ax::ValueVector& quests0)
{
    if (!ax::Layer::init())
        return false;
    _canScroll = true;
    _usingIPad = GameData::sharedData()->ipad();
    sortQuests(quests0);
    loadQuestMenu();
    _selectedQuest = 0;
    loadQuestSelector();
    loadScroller();
    loadBackButton();
    if (_questsToDisplay.empty())
        loadNoQuestsMessage();
    loadMoreArrows();
    updateMoreArrows();
    return true;
}

// PORT: -[QuestView sortQuests:]  @ 0x00137a24
// The argument is not used: the order comes from GameData. Ongoing quests come first, then the completed ones, newest
// first.
void QuestView::sortQuests(const ax::ValueVector&)
{
    auto* gd               = GameData::sharedData();
    const auto& incomplete = gd->getOrderedIncompleteQuests();
    const auto& completed  = gd->getOrderedCompletedQuests();
    const auto& all        = asList(at(gd->questData(), "Quests"));

    ValueVector ongoing;
    for (const auto& idx : incomplete)
        ongoing.push_back(at(all, static_cast<size_t>(objc::intValue(idx))));
    ValueVector done;
    for (const auto& idx : completed)
        done.push_back(at(all, static_cast<size_t>(objc::intValue(idx))));

    _questsToDisplay = ongoing;
    _questsToDisplay.insert(_questsToDisplay.end(), done.rbegin(), done.rend());
}

// PORT: -[QuestView loadQuestMenu]  @ 0x00137d48
void QuestView::loadQuestMenu()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    if (_menu)
    {
        _menu->removeFromParentAndCleanup(true);
        _menu = nullptr;
    }
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 0);

    const float k = _usingIPad ? 2.0f : 1.0f;
    int index     = 0;
    for (const auto& entry : _questsToDisplay)
    {
        const ValueMap& quest = asMap(entry);
        auto* item            = MenuItemImage::create("QuestViewSlot1.png", "QuestViewSlot2.png",
                                                      [this](ax::Object* sender) { slotPressed(sender); });
        item->setTag(index);
        float x = winSize().width - k * 148.0f;
        float y =
            k * 250.0f - static_cast<float>(index) * (item->getContentSize().height + (_usingIPad ? 10.0f : 5.0f));
        item->setPosition(Vec2(x, y));
        _menu->addChild(item, 0);

        auto* title = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(quest, "ShortDescription")));
        title->setScale(0.57f);
        title->setAnchorPoint(Vec2::ZERO);
        title->setPosition(Vec2(k * 8.0f, k * 15.0f));
        title->setColor(Color3B(255, 255, 255));
        item->addChild(title, 0);

        auto* status = Sprite::create(objc::intValue(at(quest, "Status")) == 1 ? "QuestViewSlotCompleted.png"
                                                                               : "QuestViewSlotOngoing.png");
        status->setPosition(Vec2(k * 175.0f, k * 20.0f));
        item->addChild(status, 0);

        int stars = objc::intValue(at(quest, "Stars"));
        for (int i = 0; i < stars; ++i)
        {
            auto* star = Sprite::create("QuestViewSlotStar.png");
            float sx =
                (_usingIPad ? 252.0f : 126.0f) + static_cast<float>(i) * (star->getContentSize().width - k * 5.0f);
            star->setPosition(Vec2(sx, k * 20.0f));
            item->addChild(star, 0);
        }
        ++index;
    }
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[QuestView loadQuestSelector]  @ 0x00138348
void QuestView::loadQuestSelector()
{
    if (!_questsToDisplay.empty())
    {
        auto* slot    = _menu->getChildByTag(_selectedQuest);
        _slotSelector = Sprite::create("QuestViewSlotSelector.png");
        addChild(_slotSelector, 1000);
        if (slot)
            _slotSelector->setPosition(slot->getPosition());
        else
            _slotSelector->setPosition(Vec2::ZERO);
    }
}

// PORT: -[QuestView loadScroller]  @ 0x00138448
void QuestView::loadScroller()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    _scroller = mm::create<QuestViewScroller>([&](QuestViewScroller* o) {
        return o->initWithNumberQuestsAndIndex(static_cast<int>(_questsToDisplay.size()), _selectedQuest);
    });
    float x   = winSize().width + (gd->ipad() ? -80.0f : -55.0f);
    _scroller->setPosition(Vec2(x, 0.0f));
    addChild(_scroller, 1000);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[QuestView loadQuestDialogForQuest:]  @ 0x00138638
void QuestView::loadQuestDialogForQuest(const ax::ValueMap& quest0)
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    Audio::shared().playEffect("UI Select.wav");
    if (_questDialog)
    {
        _questDialog->removeFromParentAndCleanup(true);
        _questDialog = nullptr;
    }
    _questDialog = mm::create<QuestDialog>([&](QuestDialog* o) { return o->initWithQuest(quest0); });
    _questDialog->setPosition(Vec2::ZERO);
    addChild(_questDialog, 999999);
    setButtonsTo(false);
    _menu->setVisible(false);
    if (_slotSelector)
        _slotSelector->setVisible(false);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[QuestView loadBackButton]  @ 0x00138814
void QuestView::loadBackButton()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    _backMenu = Menu::create();
    _backMenu->setPosition(Vec2::ZERO);
    addChild(_backMenu, 1000);
    auto* back = MenuItemImage::create("ApostoliBack1.png", "ApostoliBack2.png", [this](ax::Object*) { goBack(); });
    float x    = winSize().width + (gd->ipad() ? -552.0f : -275.0f);
    float y    = back->getContentSize().height * 0.5f + (gd->ipad() ? 28.0f : 15.0f);
    back->setPosition(Vec2(x, y));
    _backMenu->addChild(back, 0);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[QuestView loadNoQuestsMessage]  @ 0x00138a9c
void QuestView::loadNoQuestsMessage()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    auto* message = Sprite::create("ApostoliNoQuestMessage.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    if (!gd->ipad())
        message->setPosition(Vec2(winSize().width - 150.0f, 140.0f));
    else
        message->setPosition(Vec2(winSize().width - 297.0f, 270.0f));
    addChild(message, 10000);
}

// PORT: -[QuestView loadMoreArrows]  @ 0x00138c44
void QuestView::loadMoreArrows()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    _upMoreArrow   = Sprite::create("ApostoliMoreUpArrow.png");
    _downMoreArrow = Sprite::create("ApostoliMoreUpArrow.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    _downMoreArrow->setRotation(180.0f);
    const float k = _usingIPad ? 2.0f : 1.0f;
    _upMoreArrow->setPosition(Vec2(winSize().width - k * 150.0f, k * 280.0f));
    _downMoreArrow->setPosition(Vec2(_upMoreArrow->getPositionX(), 8.0f));
    addChild(_upMoreArrow, 100);
    addChild(_downMoreArrow, 100);
}

// PORT: -[QuestView updateMoreArrows]  @ 0x00138e50
void QuestView::updateMoreArrows()
{
    _downMoreArrow->setVisible(false);
    _upMoreArrow->setVisible(false);
}

// PORT: -[QuestView upButton]  @ 0x00138e94
void QuestView::upButton()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _canScroll = false;
    // Counts are unsigned in the original comparisons.
    unsigned sel   = static_cast<unsigned>(_selectedQuest);
    unsigned count = static_cast<unsigned>(_questsToDisplay.size());
    if (_selectedQuest < 3 || count - 3 <= sel)
        moveCursorUp();
    else
        moveMenuDown();
    _selectedQuest -= 1;
    if (!isScheduled("allowScroll"))
        schedule([this](float) { allowScroll(); }, 0.2f, "allowScroll");
    if (_questDialog)
        loadQuestDialogForQuest(asMap(at(_questsToDisplay, static_cast<size_t>(_selectedQuest))));
    updateMoreArrows();
}

// PORT: -[QuestView downButton]  @ 0x00138fbc
void QuestView::downButton()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _canScroll     = false;
    unsigned sel   = static_cast<unsigned>(_selectedQuest);
    unsigned count = static_cast<unsigned>(_questsToDisplay.size());
    if (_selectedQuest < 2 || count - 4 <= sel)
        moveCursorDown();
    else
        moveMenuUp();
    _selectedQuest += 1;
    if (!isScheduled("allowScroll"))
        schedule([this](float) { allowScroll(); }, 0.2f, "allowScroll");
    if (_questDialog)
        loadQuestDialogForQuest(asMap(at(_questsToDisplay, static_cast<size_t>(_selectedQuest))));
    updateMoreArrows();
}

// PORT: -[QuestView moveMenuUp]  @ 0x001390e4
void QuestView::moveMenuUp()
{
    float dy = slotAdvance(_menu, _usingIPad);
    _menu->runAction(MoveBy::create(0.15f, Vec2(_menu->getPositionX(), dy)));
    auto* button = firstVisibleQuestButton();
    if (!button)
        return;
    button->stopAllActions();
    button->runAction(Sequence::create(FadeOut::create(0.15f),
                                       CallFuncN::create([this](ax::Node* n) { makeInvisible(n); }), nullptr));
    for (auto* child : button->getChildren())
    {
        child->stopAllActions();
        child->runAction(FadeOut::create(0.15f));
    }
}

// PORT: -[QuestView moveMenuDown]  @ 0x00139368
void QuestView::moveMenuDown()
{
    float dy = slotAdvance(_menu, _usingIPad);
    _menu->runAction(MoveBy::create(0.15f, Vec2(_menu->getPositionX(), -dy)));
    auto* button = lastInvisibleQuestButton();
    if (!button)
        return;
    button->stopAllActions();
    button->runAction(
        Sequence::create(CallFuncN::create([this](ax::Node* n) { makeVisible(n); }), FadeIn::create(0.15f), nullptr));
    for (auto* child : button->getChildren())
    {
        child->stopAllActions();
        child->runAction(FadeIn::create(0.15f));
    }
}

// PORT: -[QuestView moveCursorUp]  @ 0x001395ec
void QuestView::moveCursorUp()
{
    float dy = slotAdvance(_menu, _usingIPad);
    _slotSelector->runAction(MoveBy::create(0.15f, Vec2(_menu->getPositionX(), dy)));
}

// PORT: -[QuestView moveCursorDown]  @ 0x00139700
void QuestView::moveCursorDown()
{
    float dy = slotAdvance(_menu, _usingIPad);
    _slotSelector->runAction(MoveBy::create(0.15f, Vec2(_menu->getPositionX(), -dy)));
}

// PORT: -[QuestView slotPressed:]  @ 0x00139818
void QuestView::slotPressed(ax::Object* pressed0)
{
    auto* pressed = dynamic_cast<ax::Node*>(pressed0);
    if (!pressed)
        return;
    int tag = pressed->getTag();
    loadQuestDialogForQuest(asMap(at(_questsToDisplay, static_cast<size_t>(tag))));
    _slotSelector->setPosition(Vec2(_slotSelector->getPositionX(), _menu->getPositionY() + pressed->getPositionY()));
    _scroller->setIndex(tag);
}

// PORT: -[QuestView setButtonsTo:]
void QuestView::setButtonsTo(bool to0)
{
    auto* gd = GameData::sharedData();
    gd->setMenuToEnabledValue(_scroller->getMenu(), to0);
    gd->setMenuToEnabledValue(_menu, to0);
}

// PORT: -[QuestView allowScroll]
void QuestView::allowScroll()
{
    unschedule("allowScroll");
    _canScroll = true;
}

// PORT: -[QuestView goBack]  @ 0x00139a10
void QuestView::goBack()
{
    Audio::shared().playEffect("UI Back.wav");
    if (!_questDialog)
    {
        // The quest log sits in the Apostoli screen, which sits in the game.
        if (auto* apostoli = getParent())
            if (auto* game = dynamic_cast<Game*>(apostoli->getParent()))
                game->closeQuestView();
        return;
    }
    _questDialog->removeFromParentAndCleanup(true);
    _questDialog = nullptr;
    setButtonsTo(true);
    _menu->setVisible(true);
    if (_slotSelector)
        _slotSelector->setVisible(true);
}

// PORT: -[QuestView firstVisibleQuestButton]  @ 0x00139af0
ax::Node* QuestView::firstVisibleQuestButton()
{
    for (auto* child : _menu->getChildren())
    {
        if (child->isVisible())
            return child;
    }
    return nullptr;
}

// PORT: -[QuestView lastInvisibleQuestButton]  @ 0x00139bd8
ax::Node* QuestView::lastInvisibleQuestButton()
{
    ax::Node* last = nullptr;
    for (auto* child : _menu->getChildren())
    {
        if (!child->isVisible())
            last = child;
    }
    return last;
}

// PORT: -[QuestView makeVisible:]  @ 0x00139cc4
void QuestView::makeVisible(ax::Node* visible0)
{
    if (visible0)
        visible0->setVisible(true);
}

// PORT: -[QuestView makeInvisible:]  @ 0x00139cd8
void QuestView::makeInvisible(ax::Node* invisible0)
{
    if (invisible0)
        invisible0->setVisible(false);
}

}  // namespace mm
