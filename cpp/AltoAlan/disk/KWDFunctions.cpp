#include "KWDFunctions.hpp"


KWDFunctions::KWDFunctions(DiskController* controller) :
  DiskFunctions(controller)
{
}

int KWDFunctions::initModifier() const {
  return _controller->wdinit() ? INIT_MODIFIER : NO_MODIFIER;
}

void KWDFunctions::block() {
  _controller->blockKWD();
}

void KWDFunctions::switchedTo() {
}
