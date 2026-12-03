#include "game/PROBattleStatus.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleStatus initWithDirection:]  @ 0x00112c48
bool PROBattleStatus::initWithDirection(const std::string& direction0)
{
    if (!ax::Node::init())
        return false;
    _direction = direction0;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadFields();
    return true;
}

// PORT: -[PROBattleStatus loadBackground]  @ 0x00112cfc
void PROBattleStatus::loadBackground()
{
    const std::string file = _direction == "Back" ? "PROBattleStatusBackNewest.png" : "PROBattleStatusFrontNewest.png";
    const bool lowQuality  = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    _background = Sprite::create(file);
    if (lowQuality)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    _originalBackgroundPosition = _background->getPosition();
}

// PORT: -[PROBattleStatus loadFields]  @ 0x00112ec0
void PROBattleStatus::loadFields()
{
    const float k     = _usingIPad ? 2.0f : 1.0f;
    const bool isBack = lowercase(_direction) == "back";

    _hpBar = mm::create<PROBar>(
        [&](PROBar* o) { return o->initWithFileAndMaxAndCurrent("PROBattleStatusHPBar.png", 100.0f, 100.0f); });
    if (isBack)
    {
        _staminaBar = mm::create<PROBar>([&](PROBar* o) {
            return o->initWithFileAndMaxAndCurrent("PROBattleStatusExperienceBar.png", 100.0f, 100.0f);
        });
        _background->addChild(_staminaBar, 0);
    }
    _background->addChild(_hpBar, 0);

    // Digits are drawn with 'o' in the outlined font, see loadWithData.
    _nameLabel = Label::createWithBMFont("KarnivoreBlack17WhiteOutline.fnt", "---");
    _nameLabel->setAnchorPoint(Vec2(0.0f, 0.0f));
    _background->addChild(_nameLabel, 1);
    _hpLabel = Label::createWithBMFont("KarnivoreBlack17WhiteOutline.fnt", "100/100");
    _hpLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    _background->addChild(_hpLabel, 1);
    _levelLabel = Label::createWithBMFont("KarnivoreBlack17WhiteOutline.fnt", "??");
    _levelLabel->setAnchorPoint(Vec2(0.0f, 0.0f));
    _background->addChild(_levelLabel, 1);
    _growthLabel = Label::createWithBMFont("KarnivoreBlack22WhiteOutline.fnt", "--");
    _growthLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    _background->addChild(_growthLabel, 1);

    auto* overlay = Sprite::create("PROBattleStatusHPBarOverlay.png");
    overlay->setAnchorPoint(Vec2(0.0f, 0.5f));
    _background->addChild(overlay, 2);
    _growthLabel->setColor(Color3B(0xff, 0xff, 0x00));

    _hpLabel->setPosition(Vec2(166.0f * k, 24.0f * k));
    _levelLabel->setPosition(Vec2(96.0f * k, 24.0f * k));
    _nameLabel->setPosition(Vec2(14.0f * k, 24.0f * k));
    _hpBar->setPosition(Vec2(12.0f * k, 21.0f * k));
    if (isBack)
        _staminaBar->setPosition(Vec2(27.0f * k, 14.0f * k));
    overlay->setPosition(Vec2(9.0f * k, 21.0f * k));
    _growthLabel->setPosition(Vec2(213.0f * k, 17.0f * k));

    _starsBar = mm::create<RatingStarsBar>([&](RatingStarsBar* o) { return o->initWithStarsAndFlipped(1.0f, true); });
    const Vec2 bgPos   = _background->getPosition();
    const Size bgSize  = _background->getContentSize();
    const float starsX = bgPos.x - bgSize.width * 0.5f + 184.0f * k;
    // The front panel sits the stars above the bottom edge, the back panel below it.
    const float starsY = isBack ? bgPos.y - bgSize.height * 0.5f - 3.0f * k : bgPos.y - bgSize.height * 0.5f + 4.0f * k;
    _starsBar->setPosition(Vec2(starsX, starsY));
    addChild(_starsBar, 100);
}

// PORT: -[PROBattleStatus loadWithData:]  @ 0x001136c8
void PROBattleStatus::loadWithData(const ax::ValueMap& data0)
{
    const float k       = _usingIPad ? 2.0f : 1.0f;
    const auto& stats   = asMap(at(data0, "Stats"));
    const float hp      = at(stats, "HP").asFloat();
    const float exp     = at(stats, "EXP").asFloat();
    const float maxHp   = at(stats, "MAXHP").asFloat();
    const float nextExp = at(stats, "NEXTEXP").asFloat();
    const int growth    = at(stats, "GROWTH").asInt();

    _hpBar->setCurrentTarget(hp);
    _hpBar->setMax(maxHp);
    if (_staminaBar)
    {
        _staminaBar->setCurrent(exp);
        _staminaBar->setCurrentTarget(exp);
        _staminaBar->setMax(nextExp);
    }
    _hpBar->instantBarRefresh();
    if (_staminaBar)
        _staminaBar->instantBarRefresh();

    // The outlined fonts draw zero as 'o'.
    _hpLabel->setString(replaceAll(nsformat("%.0f/%.0f", hp, maxHp), "0", "o"));
    _nameLabel->setString(at(data0, "Nickname").asString());
    _levelLabel->setString(replaceAll(nsformat("%d", at(stats, "LEVEL").asInt()), "0", "o"));
    _growthLabel->setString(replaceAll(nsformat("%d", growth), "0", "o"));
    _hpBar->instantBarFinish();
    if (_staminaBar)
        _staminaBar->instantBarFinish();

    // Red below 30 percent, yellow below 60, green otherwise.
    const double percent = static_cast<double>(hp) * (100.0 / static_cast<double>(maxHp));
    Color3B hpColor;
    if (percent < 30.0)
        hpColor = Color3B(0xff, 0x00, 0x00);
    else if (percent < 60.0)
        hpColor = Color3B(0xff, 0xff, 0x00);
    else
        hpColor = Color3B(0x00, 0xff, 0x00);
    _hpBar->bar()->setColor(hpColor);

    // Drop the status and buffer icons of the previous update.
    std::vector<ax::Node*> icons;
    for (auto* child : getChildren())
    {
        if (child->getTag() == 100)
            icons.push_back(child);
    }
    for (auto* icon : icons)
        removeChild(icon, true);

    const ax::ValueVector bufferIcons = bufferIconFileNamesForMicromon(data0);
    const auto& effects               = asList(at(data0, "Effects"));
    const Size bgSize                 = _background->getContentSize();
    const bool isBack                 = _direction == "Back";
    const bool isFront                = _direction == "Front";

    // Icons stack down from the panel's lower left edge (back) or lower right edge (front).
    // Terrain effects get their own spot beside the first column when other icons are shown.
    int stacked = 0;
    for (const auto& effectValue : effects)
    {
        const auto& effect     = asMap(effectValue);
        const std::string name = at(effect, "Name").asString();
        const int duration     = at(effect, "Duration").asInt();
        if (!(duration >= 2 || name == "Tired"))
            continue;

        auto* sprite = spriteForStatusEffect(name);
        if (!sprite)
            continue;
        const Size spriteSize = sprite->getContentSize();
        const bool terrainUp  = name == "TerrainUp";
        const bool crowded    = effects.size() >= 2 || !bufferIcons.empty();
        Vec2 pos;
        if (isBack)
        {
            if (terrainUp && crowded)
                pos = Vec2(spriteSize.width + 5.0f * k, -5.0f * k);
            else
                pos = Vec2(0.0f, -5.0f * k - stacked * (3.0f * k + spriteSize.height));
            sprite->setPosition(pos);
        }
        else if (isFront)
        {
            if (terrainUp && crowded)
                pos = Vec2(bgSize.width - spriteSize.width * 2.0f - 18.0f * k, -5.0f * k);
            else
                pos = Vec2(bgSize.width - spriteSize.width - 15.0f * k,
                           -5.0f * k - stacked * (3.0f * k + spriteSize.height));
            sprite->setPosition(pos);
        }
        sprite->setPosition(Vec2(sprite->getPosition().x - 113.0f * k, sprite->getPosition().y - 10.0f * k));
        addChild(sprite, 0);
        if (!terrainUp)
            stacked++;
    }

    int bufferIndex = 0;
    for (const auto& file : bufferIcons)
    {
        auto* sprite = Sprite::create(file.asString());
        if (!sprite)
            continue;
        sprite->setAnchorPoint(Vec2(0.0f, 1.0f));
        sprite->setTag(100);
        const Size spriteSize = sprite->getContentSize();
        const float y         = -5.0f * k - (stacked + bufferIndex) * (3.0f * k + spriteSize.height);
        if (isBack)
            sprite->setPosition(Vec2(0.0f, y));
        else
            sprite->setPosition(Vec2(bgSize.width - spriteSize.width - 15.0f * k, y));
        sprite->setPosition(Vec2(sprite->getPosition().x - 113.0f * k, sprite->getPosition().y - 10.0f * k));
        addChild(sprite, 0);
        bufferIndex++;
    }

    const auto& species = asMap(at(GameData::sharedData()->mobimon(), at(data0, "Name").asString()));
    if (_starsBar)
    {
        const int stars = GameData::sharedData()->starsForCategory(at(species, "Category").asString());
        _starsBar->reloadWithStars(stars < 1 ? 1.0f : static_cast<float>(stars));
    }

    if (_qualitySprite)
    {
        _qualitySprite->removeFromParentAndCleanup(true);
        _qualitySprite = nullptr;
    }
    if (_elementSprite)
    {
        _elementSprite->removeFromParentAndCleanup(true);
        // The original clears the quality sprite here a second time, not the element one.
        _qualitySprite = nullptr;
    }
    if (_capturedSprite)
    {
        _capturedSprite->removeFromParentAndCleanup(true);
        _capturedSprite = nullptr;
    }

    if (!at(species, "Category").isNull())
    {
        _qualitySprite = Sprite::create(nsformat("Quality_%@.png", uppercase(at(species, "Category").asString())));
        _qualitySprite->setAnchorPoint(Vec2(0.0f, 0.0f));
        if (!isBack)
            _qualitySprite->setPosition(Vec2(-105.0f * k, -12.0f * k));
        else
        {
            _qualitySprite->setPosition(Vec2(-113.0f * k, -20.0f * k));
            _qualitySprite->setVisible(false);
        }
        addChild(_qualitySprite, 1000);
    }

    // NSString capitalizedString: first letter upper case, the rest lower case.
    std::string element = lowercase(at(species, "Element").asString());
    if (!element.empty())
        element[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(element[0])));
    _elementSprite = Sprite::create(nsformat("%@_ElementIcon.png", element));
    _elementSprite->setPosition(Vec2(-114.0f * k, 10.0f * k));
    _elementSprite->setScale(0.35f);
    addChild(_elementSprite, 1000);

    if (isFront)
    {
        const auto& captured   = asList(at(GameData::sharedData()->playerData(), "CapturedMicromon"));
        const std::string name = at(data0, "Name").asString();
        bool isCaptured        = false;
        for (const auto& entry : captured)
        {
            if (entry.getType() == Value::Type::STRING && entry.asString() == name)
            {
                isCaptured = true;
                break;
            }
        }
        _capturedSprite = Sprite::create(isCaptured ? "MLinkerDatabaseCaptured.png" : "MLinkerDatabaseNotCaptured.png");
        _capturedSprite->setPosition(Vec2(-113.0f * k, -10.0f * k));
        addChild(_capturedSprite, 1000);
    }
}

// PORT: -[PROBattleStatus spriteForStatusEffect:]  @ 0x00114a14
ax::Sprite* PROBattleStatus::spriteForStatusEffect(const std::string& effect0)
{
    auto* sprite = Sprite::create(nsformat("StatusEffect_%@.png", effect0));
    if (!sprite)
        return nullptr;
    sprite->setAnchorPoint(Vec2(0.0f, 1.0f));
    sprite->setTag(100);
    return sprite;
}

// PORT: -[PROBattleStatus bufferIconFileNamesForMicromon:]  @ 0x00114a90
ax::ValueVector PROBattleStatus::bufferIconFileNamesForMicromon(const ax::ValueMap& micromon0)
{
    ax::ValueVector files;
    static const char* const types[] = {"AttackUp",  "AttackDown", "DefenseUp",    "DefenseDown", "SpeedUp",
                                        "SpeedDown", "AccuracyUp", "AccuracyDown", "EvasionUp",   "EvasionDown"};
    for (const char* type : types)
    {
        if (hasBufferOfTypeForMicromon(nsformat("%@Buffers", std::string(type)), micromon0))
            files.push_back(Value(nsformat("Buffer_%@.png", std::string(type))));
    }
    return files;
}

// PORT: -[PROBattleStatus hasBufferOfType:forMicromon:]  @ 0x00114c68
bool PROBattleStatus::hasBufferOfTypeForMicromon(const std::string& type0, const ax::ValueMap& micromon1)
{
    const auto& skills           = asList(at(asMap(at(GameData::sharedData()->supportData(), "BufferInfo")), type0));
    const ax::ValueVector active = buffers()->bufferNamesForMicromon(micromon1);
    for (const auto& name : active)
    {
        for (const auto& skill : skills)
        {
            if (skill.getType() == Value::Type::STRING && name.getType() == Value::Type::STRING &&
                skill.asString() == name.asString())
                return true;
        }
    }
    return false;
}

// PORT: -[PROBattleStatus buffers]  @ 0x00114dac
PROBattleBuffers* PROBattleStatus::buffers()
{
    auto* scene = dynamic_cast<PROBattleScene*>(getParent() ? getParent()->getParent() : nullptr);
    return scene ? scene->getBattleBuffers() : nullptr;
}

// PORT: -[PROBattleStatus startMoving]  @ 0x00114ddc
void PROBattleStatus::startMoving()
{
    stopMoving();
    const float dx = _usingIPad ? 6.0f : 3.0f;
    // The panel keeps bobbing sideways while it is the active one.
    _background->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.2f, Vec2(-dx, 0.0f)),
                                                                  MoveBy::create(0.2f, Vec2(dx, 0.0f)),
                                                                  DelayTime::create(0.24f), nullptr)));
}

// PORT: -[PROBattleStatus stopMoving]  @ 0x00114f14
void PROBattleStatus::stopMoving()
{
    _background->stopAllActions();
    _background->setPosition(_originalBackgroundPosition);
}

}  // namespace mm
