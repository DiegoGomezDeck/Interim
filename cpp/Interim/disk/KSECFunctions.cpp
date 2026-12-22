#include "KSECFunctions.hpp"

#include "cpu/AddressModifier.hpp"


KSECFunctions::KSECFunctions(DiskController* controller) :
  DiskFunctions(controller)
{
}

int KSECFunctions::initModifier() const {
  return AddressModifier::NONE;
}

void KSECFunctions::block() {
  _controller->blockKSEC();
}

void KSECFunctions::switchedTo() {
}
