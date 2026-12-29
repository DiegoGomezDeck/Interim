#include "AppearanceLayout.hpp"


AppearanceLayout::AppearanceLayout(double width) :
  AppearanceLayout(width, false)
{
}

AppearanceLayout::AppearanceLayout(double width, bool offersWiring) :
  _width(width),
  _offersWiring(offersWiring)
{
}

double AppearanceLayout::besideTheName() const {
  return LEFT + NAME_WIDTH + NAME_GAP;
}

bool AppearanceLayout::fitsBesideTheName() const {
  return _width - RIGHT - besideTheName() >= LEAST_SWATCHES;
}

PageRect AppearanceLayout::altosOnlyFrame() const {
  return PageRect(LEFT, 0, _width - 2 * LEFT, ALTOS_ONLY_HEIGHT);
}

PageRect AppearanceLayout::wiringFrame() const {
  return PageRect(LEFT, altosOnlyFrame().maxY(), _width - 2 * LEFT, _offersWiring ? WIRING_HEIGHT : 0);
}

PageRect AppearanceLayout::lookFrame(int look) const {
  const double height = swatchesFrame().maxY() + PADDING;
  return PageRect(0, wiringFrame().maxY() + look * height, _width, height);
}

PageRect AppearanceLayout::lookNameFrame() const {
  const double top = LINE + PADDING;
  return fitsBesideTheName() ? PageRect(LEFT, top + (SWATCHES_HEIGHT - NAME_HEIGHT) / 2, NAME_WIDTH, NAME_HEIGHT) : PageRect(LEFT, top, _width - LEFT - RIGHT, NAME_HEIGHT);
}

PageRect AppearanceLayout::swatchesFrame() const {
  const double left = fitsBesideTheName() ? besideTheName() : LEFT;
  const double top  = LINE + PADDING + (fitsBesideTheName() ? 0 : NAME_HEIGHT);
  return PageRect(left, top, _width - RIGHT - left, SWATCHES_HEIGHT);
}

PageRect AppearanceLayout::swatchFrame(int swatch, int swatches) const {
  const PageRect all   = swatchesFrame();
  const double   width = all.width() / swatches;
  return PageRect(all.minX() + swatch * width, all.minY(), width, all.height());
}

double AppearanceLayout::height() const {
  return lookFrame(LOOKS - 1).maxY();
}
