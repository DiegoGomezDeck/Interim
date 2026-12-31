#include "TypingPlace.hpp"

#include <algorithm>


TypingPlace::TypingPlace(int machine, const PageRect& hyType, double ceiling) :
  _machine(machine),
  _hyType(hyType),
  _ceiling(ceiling),
  _unit(hyType.width() / HYTYPE_WIDTH)
{
}

PageRect TypingPlace::inUnits(double x, double y, double width, double height) const {
  return PageRect(_hyType.minX() + x * _unit, _hyType.minY() + y * _unit, width * _unit, height * _unit);
}

int TypingPlace::machine() const {
  return _machine;
}

PageRect TypingPlace::opening() const {
  const PageRect highest = inUnits(SHEET_LEFT - EDGE, -HIGHEST, SHEET_WIDTH + 2 * EDGE, HIGHEST + ROLLER);
  const double   top     = std::max(_ceiling, highest.minY());
  return PageRect(highest.minX(), top, highest.width(), highest.maxY() - top);
}

PageRect TypingPlace::sheet() const {
  return inUnits(SHEET_LEFT, ROLLER - UNDER_THE_LINE - BLANK_AT_TOP, SHEET_WIDTH, BLANK_AT_TOP + SHEET_WIDTH * SHEET_SHAPE);
}

PageRect TypingPlace::inked() const {
  return inUnits(SHEET_LEFT, ROLLER - UNDER_THE_LINE, SHEET_WIDTH, SHEET_WIDTH * SHEET_SHAPE);
}

PageRect TypingPlace::slot() const {
  return inUnits(SLOT_LEFT, SLOT_TOP, SLOT_WIDTH, SLOT_HEIGHT);
}

PageRect TypingPlace::carriage() const {
  return inUnits(SHEET_LEFT - CARRIAGE_WIDTH / 2, CARRIAGE_TOP, CARRIAGE_WIDTH, CARRIAGE_HIGH);
}

double TypingPlace::travel() const {
  return SHEET_WIDTH * _unit;
}

bool TypingPlace::operator==(const TypingPlace& other) const {
  return _machine == other._machine && _hyType == other._hyType && _ceiling == other._ceiling && _unit == other._unit;
}
