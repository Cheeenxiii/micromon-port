#include "game/LootLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
int priceOf(const std::string& item)
{
    return objc::intValue(at(asMap(at(GameData::sharedData()->itemsData(), item)), "Price"));
}

void setAlphaFormat(int n)
{
    switch (n)
    {
    case 1:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
        break;
    case 6:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
        break;
    case 7:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
        break;
    }
}
}  // namespace

// PORT: -[LootLayer initWithReward:withHPValue:andStaminaValue:]  @ 0x001d5370
bool LootLayer::initWithRewardWithHPValueAndStaminaValue(int reward0, int value1, int value2)
{
    if (!Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesBegan = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesBeganWithEvent(t, e); };
    touches->onTouchesMoved = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesMovedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _targetReward = reward0;
    _sprites.clear();
    _hpValue           = value1;
    _staminaValue      = value2;
    GameData* data     = GameData::sharedData();
    _displayedGold     = data->gold();
    _displayedDiamonds = data->diamonds();
    _usingIPad         = data->ipad();
    loadGoldBar();
    updateGoldBar();
    loadNextButton();
    calculateLoot();
    throwLoot();
    schedule([this](float) { updateGoldBar(); }, 0.02f, "updateGoldBar");
    return true;
}

// PORT: -[LootLayer onEnter]  @ 0x001d552c
void LootLayer::onEnter()
{
    ax::Layer::onEnter();
}

// PORT: -[LootLayer loadGoldBar]  @ 0x001d5558
void LootLayer::loadGoldBar()
{
    GameData* data = GameData::sharedData();
    if (data->lowQualityMode())
        setAlphaFormat(6);
    auto* bar = Sprite::create("LootLayerBar.png");
    bar->setAnchorPoint(Vec2(0.0f, 1.0f));
    bar->setPosition(Vec2(0.0f, winSize().height));
    addChild(bar, 0);

    auto* diamondIcon = Sprite::create("MicroWheelBarsDiamond.png");
    auto* goldIcon    = Sprite::create("ShoppingBarsGold.png");
    const int scale   = _usingIPad ? 2 : 1;
    diamondIcon->setPosition(Vec2(_usingIPad ? 100.0f : 50.0f, bar->getContentSize().height * 0.5f));
    goldIcon->setPosition(Vec2(_usingIPad ? 400.0f : 200.0f, bar->getContentSize().height * 0.5f));
    bar->addChild(diamondIcon, 0);
    bar->addChild(goldIcon, 0);

    _diamondLabel = Label::createWithBMFont("Karnivore20White.fnt", nsformat("%d", data->diamonds()));
    _diamondLabel->setPosition(Vec2(static_cast<float>(scale * 0x3a), static_cast<float>(scale * 0xf)));
    diamondIcon->addChild(_diamondLabel, 0);
    _goldLabel = Label::createWithBMFont("Karnivore20White.fnt", nsformat("%d", data->gold()));
    _goldLabel->setPosition(Vec2(static_cast<float>(scale * 0x37), static_cast<float>(scale * 0xf)));
    goldIcon->addChild(_goldLabel, 0);

    auto* buyDiamonds = MenuItemImage::create("LootLayerBuyDiamonds1.png", "LootLayerBuyDiamonds2.png",
                                              [this](ax::Object*) { wantToBuyDiamonds(); });
    auto* buyGold     = MenuItemImage::create("LootLayerBuyGold1.png", "LootLayerBuyGold2.png",
                                              [this](ax::Object*) { wantToBuyGold(); });
    buyDiamonds->setPosition(Vec2(static_cast<float>(scale * 0x7b), static_cast<float>(scale * 0xd)));
    buyGold->setPosition(Vec2(static_cast<float>(scale * 0x10a), static_cast<float>(scale * 0xd)));
    auto* menu = Menu::create(buyDiamonds, buyGold, nullptr);
    menu->setPosition(Vec2::ZERO);
    bar->addChild(menu, 1);
    if (data->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[LootLayer calculateLoot]  @ 0x001d5a60
void LootLayer::calculateLoot()
{
    GameData* data = GameData::sharedData();
    _lootItems     = data->lootItems();
    _itemsToThrow.clear();

    // Fill the reward with random items from the loot table, dropping those that no longer fit.
    ValueVector pool = _lootItems;
    removeLootFromWithPriceHigherThan(pool, _targetReward);
    int total = 0;
    if (!pool.empty() && _targetReward > 0)
    {
        int tries = 0;
        do
        {
            if (pool.empty() || tries > 99)
                break;
            const std::string item = objc::str(at(pool, randomUniform(static_cast<uint32_t>(pool.size()))));
            _itemsToThrow.emplace_back(item);
            total += priceOf(item);
            removeLootFromWithPriceHigherThan(pool, _targetReward - total);
            tries += 1;
        } while (total < _targetReward);
    }

    // With six or more items the cheapest ones (all but four) are swapped for a few dearer items worth the same.
    if (_itemsToThrow.size() > 5)
    {
        const ValueVector cheapest = getCheapestItemsFrom(static_cast<int>(_itemsToThrow.size()) - 4, _itemsToThrow);
        int cheapestValue          = 0;
        for (const auto& item : cheapest)
            cheapestValue += priceOf(objc::str(item));
        ValueVector replacements;
        if (cheapestValue > 0)
        {
            int replaced = 0;
            int count    = 1;
            while (true)
            {
                const std::string item = mostExpensiveLootWithPriceLowerThan(cheapestValue - replaced);
                if (item.empty())
                    break;
                replacements.emplace_back(item);
                replaced += priceOf(item);
                if (cheapestValue <= replaced)
                    break;
                const bool last = count > 9;
                count += 1;
                if (last)
                    break;
            }
        }
        for (const auto& item : cheapest)
            data->removeOneStringFromArray(objc::str(item), _itemsToThrow);
        for (const auto& item : replacements)
            _itemsToThrow.push_back(item);
    }

    // The healing orbs share the HP and stamina rewards equally.
    _orbsToThrow        = static_cast<int>(randomUniform(3)) + 5;
    _hpValuePerOrb      = _hpValue / _orbsToThrow;
    _staminaValuePerOrb = _staminaValue / _orbsToThrow;
}

// PORT: -[LootLayer throwLoot]  @ 0x001d60f0
void LootLayer::throwLoot()
{
    const int itemCount = static_cast<int>(_itemsToThrow.size());
    const int total     = _orbsToThrow + itemCount;
    const int u         = _usingIPad ? 2 : 1;
    for (int index = 0; index < total; ++index)
    {
        Sprite* sprite;
        if (index < itemCount)
        {
            const std::string name = objc::str(at(_itemsToThrow, static_cast<size_t>(index)));
            const std::string icon = objc::str(at(asMap(at(GameData::sharedData()->itemsData(), name)), "Icon"));
            sprite                 = Sprite::create(icon);
            sprite->setTag(index);
        }
        else
        {
            sprite = Sprite::create("HealOrb.png");
            sprite->setTag(-100);
        }
        // Everything starts off to the right of the screen and drops into the catch area.
        const int startX = u * 400 + static_cast<int>(randomUniform(_usingIPad ? 0x46 : 0x23));
        const int startY = u * 0xc3 + static_cast<int>(randomUniform(static_cast<uint32_t>(u * 0xf)));
        sprite->setPosition(Vec2(static_cast<float>(startX), static_cast<float>(startY)));
        sprite->setScale(1.0f);
        addChild(sprite, 1);
        sprite->setOpacity(0);
        const int rollY   = static_cast<int>(randomUniform(static_cast<uint32_t>(u * 60)));
        const int rollLob = static_cast<int>(randomUniform(static_cast<uint32_t>(u * 45)));
        if (index < itemCount)
        {
            // Items come one after another, 0.17 s apart, and land in a row.
            const float delay = static_cast<float>(static_cast<double>(index) * 0.17);
            sprite->runAction(Sequence::create(DelayTime::create(delay), FadeIn::create(0.65f), nullptr));
            const Vec2 jump(static_cast<float>(u * 5 * 4 - u * 45 * index), static_cast<float>(u * 5 * -2 - rollY));
            sprite->runAction(Sequence::create(DelayTime::create(delay),
                                               JumpBy::create(0.65f, jump, static_cast<float>(u * 45 + rollLob), 1),
                                               nullptr));
        }
        else
        {
            sprite->runAction(FadeIn::create(0.65f));
            const int landX = static_cast<int>(randomUniform(static_cast<uint32_t>(u * 0xd2)));
            const int landY = static_cast<int>(randomUniform(static_cast<uint32_t>(u * 60)));
            const Vec2 jump(static_cast<float>(u * -250 + landX), static_cast<float>(u * -0x46 + landY));
            sprite->runAction(JumpBy::create(0.65f, jump, static_cast<float>(u * 45 + rollLob), 1));
        }
        _sprites.pushBack(sprite);
    }
}

// PORT: -[LootLayer loadNextButton]  @ 0x001d661c
void LootLayer::loadNextButton()
{
    GameData* data = GameData::sharedData();
    if (data->lowQualityMode())
        setAlphaFormat(1);
    _nextButton =
        MenuItemImage::create("LootLayerNext1.png", "LootLayerNext2.png", [this](ax::Object*) { nextButtonPressed(); });
    if (data->lowQualityMode())
        setAlphaFormat(7);
    _nextButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    const int u = _usingIPad ? 2 : 1;
    _nextButton->setPosition(Vec2(winSize().width - static_cast<float>(u * 5), static_cast<float>(u * 0x19)));
    auto* menu = Menu::create(_nextButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 0);
}

// PORT: -[LootLayer loadAllButton]  @ 0x001d6810
void LootLayer::loadAllButton()
{
    GameData* data = GameData::sharedData();
    if (data->lowQualityMode())
        setAlphaFormat(1);
    _allButton =
        MenuItemImage::create("LootLayerAll1.png", "LootLayerAll2.png", [this](ax::Object*) { allButtonPressed(); });
    if (data->lowQualityMode())
        setAlphaFormat(7);
    _allButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    const int u = _usingIPad ? 2 : 1;
    _allButton->setPosition(Vec2(winSize().width - static_cast<float>(u * 5), static_cast<float>(u * 100)));
    auto* menu = Menu::create(_allButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 0);
}

// PORT: -[LootLayer nextButtonPressed]  @ 0x001d6a04
void LootLayer::nextButtonPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _nextButton->setEnabled(false);
    _nextButton->setVisible(false);
    auto* scene = getParent() ? dynamic_cast<PROBattleScene*>(getParent()->getParent()) : nullptr;
    if (_sprites.empty())
    {
        if (scene)
            scene->lootLayerNextButtonPressed();
        return;
    }
    // Whatever is still lying around is collected first, then the loot screen closes.
    allButtonPressed();
    if (scene)
        scene->schedule([scene](float) { scene->lootLayerNextButtonPressed(); }, 1.5f, "lootLayerNextButtonPressed");
}

void LootLayer::flyToCollector(ax::Sprite* sprite)
{
    const int u       = _usingIPad ? 2 : 1;
    const float jumpH = _usingIPad ? 100.0f : 50.0f;
    Vec2 target;
    if (sprite->getTag() < 0)
        target = Vec2(static_cast<float>(u * 0x46), static_cast<float>(u * 0xb4));
    else
        target = Vec2(static_cast<float>(u * 0xa0), winSize().height);
    sprite->runAction(JumpTo::create(0.5f, target, jumpH, 1));
}

// PORT: -[LootLayer allButtonPressed]  @ 0x001d6b00
void LootLayer::allButtonPressed()
{
    Audio::shared().playEffect("UI Select.wav");
    const ax::Vector<ax::Sprite*> pending = _sprites;
    int index                             = 0;
    for (auto* sprite : pending)
    {
        _sprites.eraseObject(sprite);
        flyToCollector(sprite);
        const float delay = static_cast<float>(static_cast<double>(index) * 0.1 + 0.1);
        sprite->runAction(Sequence::create(FadeOut::create(0.5f), DelayTime::create(delay),
                                           CallFuncN::create([this](ax::Node* n) { consumeSprite(n); }), nullptr));
        index += 1;
    }
}

// PORT: -[LootLayer removeLootFrom:withPriceHigherThan:]  @ 0x001d6ed8
void LootLayer::removeLootFromWithPriceHigherThan(ax::ValueVector& from0, int than1)
{
    ValueVector tooExpensive;
    for (const auto& item : from0)
    {
        if (than1 < priceOf(objc::str(item)))
            tooExpensive.push_back(item);
    }
    // -removeObject: drops every copy of the item.
    for (const auto& item : tooExpensive)
        objc::removeObject(from0, item);
}

// PORT: -[LootLayer getCheapest:itemsFrom:]  @ 0x001d70c8
ax::ValueVector LootLayer::getCheapestItemsFrom(int cheapest0, const ax::ValueVector& from1)
{
    ValueVector remaining = from1;
    ValueVector result;
    for (int n = cheapest0; n > 0; --n)
    {
        const int index = cheapestItemIndexFrom(remaining);
        result.push_back(at(remaining, static_cast<size_t>(index)));
        remaining.erase(remaining.begin() + index);
    }
    return result;
}

// PORT: -[LootLayer cheapestItemIndexFrom:]  @ 0x001d7184
int LootLayer::cheapestItemIndexFrom(const ax::ValueVector& from0)
{
    int cheapestIndex = 0;
    int cheapestPrice = 1000;
    int index         = 0;
    for (const auto& item : from0)
    {
        const int price = priceOf(objc::str(item));
        if (price < cheapestPrice)
        {
            cheapestIndex = index;
            cheapestPrice = price;
        }
        index += 1;
    }
    return cheapestIndex;
}

// PORT: -[LootLayer mostExpensiveLootWithPriceLowerThan:]  @ 0x001d72c8
std::string LootLayer::mostExpensiveLootWithPriceLowerThan(int than0)
{
    std::string best;
    int bestPrice = 0;
    for (const auto& entry : _lootItems)
    {
        const std::string item = objc::str(entry);
        const int price        = priceOf(item);
        if (price < than0 && bestPrice < price)
        {
            bestPrice = price;
            best      = item;
        }
    }
    return best;
}

// Touching a loot sprite (or dragging over it) collects the first sprite under the finger.
void LootLayer::collectSpriteAt(const ax::Vec2& location)
{
    const Vec2 local = convertToNodeSpace(location);
    const Rect probe(local.x - 5.0f, local.y - 5.0f, 10.0f, 10.0f);
    Sprite* hit = nullptr;
    for (auto* sprite : _sprites)
    {
        if (probe.intersectsRect(sprite->getBoundingBox()))
        {
            hit = sprite;
            break;
        }
    }
    if (!hit)
        return;
    Audio::shared().playEffect("UI Select.wav");
    _sprites.eraseObject(hit);
    flyToCollector(hit);
    hit->runAction(
        Sequence::create(FadeOut::create(0.5f), CallFuncN::create([this](ax::Node* n) { consumeSprite(n); }), nullptr));
}

// PORT: -[LootLayer ccTouchesBegan:withEvent:]  @ 0x001d740c
void LootLayer::ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0, ax::Event* event1)
{
    if (began0.empty())
        return;
    collectSpriteAt(began0.front()->getLocation());
}

// PORT: -[LootLayer ccTouchesMoved:withEvent:]  @ 0x001d78cc
void LootLayer::ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0, ax::Event* event1)
{
    if (moved0.empty())
        return;
    collectSpriteAt(moved0.front()->getLocation());
}

// PORT: -[LootLayer consumeSprite:]  @ 0x001d7d8c
void LootLayer::consumeSprite(ax::Node* sprite0)
{
    if (sprite0->getTag() < 0)
    {
        // A healing orb lands on the party bar.
        auto* scene = getParent() ? dynamic_cast<PROBattleScene*>(getParent()->getParent()) : nullptr;
        if (scene)
        {
            scene->healBackMicromonHPFor(_hpValuePerOrb);
            scene->healBackMicromonStaminaFor(_staminaValuePerOrb);
        }
        Audio::shared().playEffect("healpostbattle_sfx.wav");
    }
    else
    {
        const std::string item = objc::str(at(_itemsToThrow, static_cast<size_t>(sprite0->getTag())));
        const int price        = priceOf(item);
        GameData* data         = GameData::sharedData();
        data->setGold(data->gold() + price);
        Guardian::sharedGuardian()->addGold(price);
        const Size ws = winSize();
        coinSplashAt(Vec2(ws.width * 0.5f - (_usingIPad ? 120.0f : 60.0f), ws.height - (_usingIPad ? 50.0f : 25.0f)));
        Audio::shared().playEffect("Chiching SFX.wav");
        updateGoldBar();
    }
    sprite0->removeFromParentAndCleanup(true);
}

// PORT: -[LootLayer updateGoldBar]  @ 0x001d8090
void LootLayer::updateGoldBar()
{
    // The counters run towards the real amounts a few units per tick.
    auto approach = [](int& shown, int target) {
        const int distance = std::abs(shown - target);
        const int step     = distance < 0x33 ? 2 : 5;
        if (shown < target)
            shown = std::min(shown + step, target);
        else if (shown > target)
            shown = std::max(shown - step, target);
    };
    if (_goldLabel)
    {
        const int gold = GameData::sharedData()->gold();
        if (_displayedGold != gold)
        {
            approach(_displayedGold, gold);
            _goldLabel->setString(nsformat("%d", _displayedGold));
        }
    }
    if (!_diamondLabel)
        return;
    const int diamonds = GameData::sharedData()->diamonds();
    if (_displayedDiamonds == diamonds)
        return;
    approach(_displayedDiamonds, diamonds);
    _diamondLabel->setString(nsformat("%d", _displayedDiamonds));
}

// PORT: -[LootLayer coinSplashAt:]  @ 0x001d8210
void LootLayer::coinSplashAt(const ax::Vec2& at0)
{
    const int u = _usingIPad ? 2 : 1;
    int coins   = static_cast<int>(randomUniform(4)) + 3;
    while (coins > 0)
    {
        auto* coin = Sprite::create("General_Gold.png");
        coin->setPosition(at0);
        coin->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.3f, -1.0f, 1.0f), ScaleTo::create(0.3f, 1.0f, 1.0f), nullptr)));
        const int spreadX  = static_cast<int>(randomUniform(_usingIPad ? 0x1b8 : 0xdc));
        const int spreadY  = static_cast<int>(randomUniform(_usingIPad ? 0xa0 : 0x50));
        const int lift     = static_cast<int>(randomUniform(static_cast<uint32_t>(u * 0x1e)));
        const float height = static_cast<float>(lift + (_usingIPad ? 0x32 : 0x19));
        const Vec2 jump(static_cast<float>(u * -0x7d + spreadX), static_cast<float>(u * 5 * -2 - spreadY));
        coin->runAction(JumpBy::create(1.0f, jump, height, 1));
        coin->runAction(Sequence::create(FadeTo::create(1.0f, 0),
                                         CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
        addChild(coin, 10);
        coins -= 1;
    }
}

// PORT: -[LootLayer wantToBuyDiamonds]  @ 0x001d84b8
void LootLayer::wantToBuyDiamonds()
{
    if (auto* scene = PremiumShop::sceneForBuyingDiamonds())  // nullptr until PremiumShop is ported
        Director::getInstance()->pushScene(scene);
}

// PORT: -[LootLayer wantToBuyGold]  @ 0x001d8510
void LootLayer::wantToBuyGold()
{
    if (auto* scene = PremiumShop::sceneForBuyingGold())  // nullptr until PremiumShop is ported
        Director::getInstance()->pushScene(scene);
}

// PORT: -[LootLayer killSprite:]  @ 0x001d8568
void LootLayer::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

}  // namespace mm
