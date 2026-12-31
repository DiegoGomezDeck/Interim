#include "AppearanceLayout.hpp"


AppearanceLayout::AppearanceLayout(double width) :
  AppearanceLayout(width, false, false)
{
}

AppearanceLayout::AppearanceLayout(double width, bool offersWiring, bool showsBackgroundAndBorder) :
  _width(width),
  _offersWiring(offersWiring),
  _showsBackgroundAndBorder(showsBackgroundAndBorder)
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

PageRect AppearanceLayout::fullRowUnder(const PageRect& row, double height) const {
  return PageRect(0, row.maxY(), _width, height);
}

double AppearanceLayout::lookHeight() const {
  return swatchesFrame().maxY() + PADDING;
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

PageRect AppearanceLayout::altosFrame() const {
  return fullRowUnder(roomButtonFrame(), lookHeight());
}

PageRect AppearanceLayout::backgroundAndBorderFrame() const {
  return rowUnder(altosFrame(), BACKGROUND_AND_BORDER_HEIGHT);
}

PageRect AppearanceLayout::backgroundFrame() const {
  return fullRowUnder(backgroundAndBorderFrame(), lookHeight());
}

PageRect AppearanceLayout::borderFrame() const {
  return fullRowUnder(backgroundFrame(), lookHeight());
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
  return (_showsBackgroundAndBorder ? borderFrame() : backgroundAndBorderFrame()).maxY();
}
