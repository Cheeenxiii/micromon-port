#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class KeyItems : public ax::Node
{
public:
    KeyItems() = default;
    ~KeyItems() override { AX_SAFE_RELEASE(_backgroundTexture); }

    bool init() override;   // -[KeyItems init]
    void loadBackground();  // -[KeyItems loadBackground]
    void loadMenu();        // -[KeyItems loadMenu]
    void toggle();          // -[KeyItems toggle]
    void useLamp();         // -[KeyItems useLamp]
    void useAxe();          // -[KeyItems useAxe]
    void usePickaxe();      // -[KeyItems usePickaxe]
    void useShovel();       // -[KeyItems useShovel]
    void useRod();          // -[KeyItems useRod]
    void useBomb();         // -[KeyItems useBomb]
    void updateMovement();  // -[KeyItems updateMovement]

protected:
    ax::Menu* _menu{nullptr};                    // 0xe8
    ax::Sprite* _background{nullptr};            // 0xec
    ax::Texture2D* _backgroundTexture{nullptr};  // 0xf0
    bool _open{};                                // 0xf4
    ax::MenuItemImage* _lamp{nullptr};           // 0xf8
    ax::MenuItemImage* _axe{nullptr};            // 0xfc
    ax::MenuItemImage* _pickaxe{nullptr};        // 0x100
    ax::MenuItemImage* _shovel{nullptr};         // 0x104
    ax::MenuItemImage* _rod{nullptr};            // 0x108
    ax::MenuItemImage* _bomb{nullptr};           // 0x10c
    int _testSoundIndex{};                       // 0x110
    int _sound1{};                               // 0x114
    int _sound2{};                               // 0x118
    int _sound3{};                               // 0x11c
    int _sound4{};                               // 0x120
    int _sound5{};                               // 0x124
};
}  // namespace mm
