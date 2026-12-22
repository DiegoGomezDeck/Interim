#include "KWDFunctions.hpp"

#include "cpu/AddressModifier.hpp"


KWDFunctions::KWDFunctions(DiskController* controller) :
  DiskFunctions(controller)
{
}

int KWDFunctions::initModifier() const {
  return _controller->wdinit() ? INIT_MODIFIER : AddressModifier::NONE;
}

void KWDFunctions::block() {
  _controller->blockKWD();
}

void KWDFunctions::switchedTo() {
}
