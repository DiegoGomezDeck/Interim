#include "TridentOutputFunctions.hpp"


TridentOutputFunctions::TridentOutputFunctions(TridentController* controller) :
  TridentFunctions(controller)
{
}

void TridentOutputFunctions::block() {
  _controller->blockOutput();
}
