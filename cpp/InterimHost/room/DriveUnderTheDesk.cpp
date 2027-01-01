#include "DriveUnderTheDesk.hpp"

#include <algorithm>


DriveUnderTheDesk::DriveUnderTheDesk(const AltoFrames& alto, const AltoDevice& drive) :
  _desk(alto.body()),
  _unit(alto.body().width() / DESK_WIDTH),
  _drive(drive),
  _letters(DeviceLetters::fitting(drive.name(), WIDEST_NAME * _unit, LARGEST_NAME))
{
}

double DriveUnderTheDesk::nameWidth() const {
  return _letters.widthOf(_drive.name());
}

double DriveUnderTheDesk::lampSide() const {
  return std::max(LEAST_LAMP, std::min(LAMP * _unit, _letters.height()));
}

double DriveUnderTheDesk::left() const {
  return _desk.minX() + LEFT_OF_THE_MOUSE * _unit - (lampSide() + GAP + nameWidth()) / 2;
}

PageRect DriveUnderTheDesk::onTheFront(double left, double width, double height) const {
  return PageRect(left, _desk.maxY() - (_letters.height() + height) / 2, width, height);
}

PageRect DriveUnderTheDesk::lamp() const {
  return onTheFront(left(), lampSide(), lampSide());
}

DrawnDevice DriveUnderTheDesk::drawn() const {
  return DrawnDevice(_drive, lamp(), onTheFront(lamp().maxX() + GAP, nameWidth(), _letters.height()));
}
