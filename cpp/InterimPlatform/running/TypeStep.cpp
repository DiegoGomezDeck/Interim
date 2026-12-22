#include "TypeStep.hpp"


TypeStep::TypeStep(int station, const std::string& text) :
  _station(station),
  _text(text)
{
}

long long TypeStep::cycles() const {
  return 0;
}

void TypeStep::performOn(OperatedRoom* room) const {
  room->type(_station, _text);
}
