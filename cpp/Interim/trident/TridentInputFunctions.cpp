#include "TridentInputFunctions.hpp"


TridentInputFunctions::TridentInputFunctions(TridentController* controller) :
  TridentFunctions(controller)
{
}

void TridentInputFunctions::block() {
  _controller->blockInput();
}
