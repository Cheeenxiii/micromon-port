#include "game/HatcheryCurrencyView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryCurrencyView init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool HatcheryCurrencyView::init()
{
  if (!ax::Node::init())
    return false;
  {
    this->loadLabels();
    this->updateLabels();
  }
  return true;
}

// PORT: -[HatcheryCurrencyView loadLabels]  @ 0x00149e18
void HatcheryCurrencyView::loadLabels()
{
    TODO_PORT();
}

// PORT: -[HatcheryCurrencyView plusGold]
// PORT-AUTO: tools/codegen/transpile.py (review)
void HatcheryCurrencyView::plusGold()
{
  return;
}

// PORT: -[HatcheryCurrencyView plusDiamond]
// PORT-AUTO: tools/codegen/transpile.py (review)
void HatcheryCurrencyView::plusDiamond()
{
  return;
}

// PORT: -[HatcheryCurrencyView deactivate]  @ 0x0014a174
void HatcheryCurrencyView::deactivate()
{
    TODO_PORT();
}

// PORT: -[HatcheryCurrencyView activate]  @ 0x0014a24c
void HatcheryCurrencyView::activate()
{
    TODO_PORT();
}

// PORT: -[HatcheryCurrencyView updateLabels]  @ 0x0014a324
void HatcheryCurrencyView::updateLabels()
{
    TODO_PORT();
}

}  // namespace mm
