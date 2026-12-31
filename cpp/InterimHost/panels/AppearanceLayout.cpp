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

PageRect AppearanceLayout::rowUnder(const PageRect& row, double height) const {
  return PageRect(LEFT, row.maxY(), _width - 2 * LEFT, height);
}

PageRect AppearanceLayout::titleBarsFrame() const {
  return PageRect(LEFT, 0, _width - 2 * LEFT, TITLE_BARS_HEIGHT);
}

PageRect AppearanceLayout::wiringFrame() const {
  return rowUnder(titleBarsFrame(), _offersWiring ? WIRING_HEIGHT : 0);
}

PageRect AppearanceLayout::hardwareSoundFrame() const {
  return rowUnder(wiringFrame(), HARDWARE_SOUND_HEIGHT);
}

PageRect AppearanceLayout::fansAndMotorsFrame() const {
  return rowUnder(hardwareSoundFrame(), FANS_AND_MOTORS_HEIGHT);
}

PageRect AppearanceLayout::roomButtonFrame() const {
  return rowUnder(fansAndMotorsFrame(), ROOM_BUTTON_HEIGHT);
}

PageRect AppearanceLayout::lookFrame(int look) const {
  const double height = swatchesFrame().maxY() + PADDING;
  return PageRect(0, roomButtonFrame().maxY() + look * height, _width, height);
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
