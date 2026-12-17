#include "KSECFunctions.hpp"


KSECFunctions::KSECFunctions(DiskController* controller) :
  DiskFunctions(controller)
{
}

int KSECFunctions::initModifier() const {
  return NO_MODIFIER;
}

void KSECFunctions::block() {
  _controller->blockKSEC();
}

void KSECFunctions::switchedTo() {
  _controller->disableSeclate();
}
