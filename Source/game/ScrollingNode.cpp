#include "game/ScrollingNode.h"

using namespace ax;

namespace mm
{
// PORT: -[ScrollingNode scrollViewDidScroll:]  @ 0x0011f8e0
void ScrollingNode::scrollViewDidScroll(ax::Object* scroll0)
{
    TODO_PORT();
}

// PORT: -[ScrollingNode onEnter]  @ 0x0011f924
void ScrollingNode::onEnter()
{
    TODO_PORT();
    ax::Node::onEnter();
}

// PORT: -[ScrollingNode onExit]  @ 0x0011f99c
void ScrollingNode::onExit()
{
    TODO_PORT();
    ax::Node::onExit();
}

// PORT: -[ScrollingNode init]  @ 0x0011f9e8
bool ScrollingNode::init()
{
    TODO_PORT();
    return ax::Node::init();
}

}  // namespace mm
