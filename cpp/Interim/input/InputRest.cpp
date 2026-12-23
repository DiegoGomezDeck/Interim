#include "InputRest.hpp"


InputRest::InputRest() :
  _known(false)
{
}

void InputRest::inputArrived() {
  _known = false;
}

void InputRest::remember() {
  _known = true;
}

bool InputRest::isKnown() const {
  return _known;
}
