#include "AppearanceLayout.hpp"

#include "SetupSetting.hpp"


AppearanceLayout::AppearanceLayout(double width) :
  AppearanceLayout(width, false, false)
{
}

AppearanceLayout::AppearanceLayout(double width, bool offersWiring, bool showsBackgroundAndBorder) :
  AppearanceLayout(width, offersWiring, showsBackgroundAndBorder, std::vector<std::string>())
{
}

AppearanceLayout::AppearanceLayout(double width, bool offersWiring, bool showsBackgroundAndBorder, const std::vector<std::string>& marked) :
  _width(width),
  _offersWiring(offersWiring),
  _showsBackgroundAndBorder(showsBackgroundAndBorder),
  _marked(marked)
{
}

bool AppearanceLayout::isMarked(const std::string& setting) const {
  for (const std::string& marked : _marked) {
    if (marked == setting) {
      return true;
    }
  }
  return false;
}

double AppearanceLayout::bottomOf(const std::string& setting) const {
  return rowOf(setting).maxY() + (isMarked(setting) ? MARK_HEIGHT : 0);
}

PageRect AppearanceLayout::rowOf(const std::string& setting) const {
  if (setting == SetupSetting::TITLE_BARS) {
    return titleBarsFrame();
  }
  if (setting == SetupSetting::CABLE_AND_DEVICES) {
    return wiringFrame();
  }
  if (setting == SetupSetting::HARDWARE_SOUND) {
    return hardwareSoundFrame();
  }
  if (setting == SetupSetting::FANS_AND_MOTORS) {
    return fansAndMotorsFrame();
  }
  if (setting == SetupSetting::ROOM_BUTTON) {
    return roomButtonFrame();
  }
  if (setting == SetupSetting::ALTOS) {
    return altosFrame();
  }
  return setting == SetupSetting::BACKGROUND ? backgroundFrame() : borderFrame();
}

PageRect AppearanceLayout::markFrame(const std::string& setting) const {
  return PageRect(LEFT, bottomOf(setting) - UNDER_THE_MARK - MARK_HEIGHT, _width - 2 * LEFT, MARK_HEIGHT);
}

PageRect AppearanceLayout::groundFrame(const std::string& setting) const {
  const double top = rowOf(setting).minY();
  return PageRect(0, top, _width, bottomOf(setting) - top);
}

double AppearanceLayout::besideTheName() const {
  return LEFT + NAME_WIDTH + NAME_GAP;
}

bool AppearanceLayout::fitsBesideTheName() const {
  return _width - RIGHT - besideTheName() >= LEAST_SWATCHES;
}

PageRect AppearanceLayout::rowUnder(const std::string& setting, double height) const {
  return PageRect(LEFT, bottomOf(setting), _width - 2 * LEFT, height);
}

PageRect AppearanceLayout::fullRowUnder(double top, double height) const {
  return PageRect(0, top, _width, height);
}

double AppearanceLayout::lookHeight() const {
  return swatchesFrame().maxY() + PADDING;
}

PageRect AppearanceLayout::titleBarsFrame() const {
  return PageRect(LEFT, 0, _width - 2 * LEFT, TITLE_BARS_HEIGHT);
}

PageRect AppearanceLayout::wiringFrame() const {
  return rowUnder(SetupSetting::TITLE_BARS, _offersWiring ? WIRING_HEIGHT : 0);
}

PageRect AppearanceLayout::hardwareSoundFrame() const {
  return rowUnder(SetupSetting::CABLE_AND_DEVICES, HARDWARE_SOUND_HEIGHT);
}

PageRect AppearanceLayout::fansAndMotorsFrame() const {
  return rowUnder(SetupSetting::HARDWARE_SOUND, FANS_AND_MOTORS_HEIGHT);
}

PageRect AppearanceLayout::roomButtonFrame() const {
  return rowUnder(SetupSetting::FANS_AND_MOTORS, ROOM_BUTTON_HEIGHT);
}

PageRect AppearanceLayout::altosFrame() const {
  return fullRowUnder(bottomOf(SetupSetting::ROOM_BUTTON), lookHeight());
}

PageRect AppearanceLayout::backgroundAndBorderFrame() const {
  return rowUnder(SetupSetting::ALTOS, BACKGROUND_AND_BORDER_HEIGHT);
}

PageRect AppearanceLayout::backgroundFrame() const {
  return fullRowUnder(backgroundAndBorderFrame().maxY(), lookHeight());
}

PageRect AppearanceLayout::borderFrame() const {
  return fullRowUnder(bottomOf(SetupSetting::BACKGROUND), lookHeight());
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
  return _showsBackgroundAndBorder ? bottomOf(SetupSetting::BORDER) : backgroundAndBorderFrame().maxY();
}
