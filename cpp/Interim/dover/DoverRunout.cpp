#include "DoverRunout.hpp"

#include "dover/DoverEngine.hpp"


void DoverRunout::printRequest(DoverEngine* engine) {
  engine->requestSheet();
}

void DoverRunout::endOfCycle(DoverEngine* engine) {
  if (engine->sheetRequested()) {
    engine->innerLoop();
  } else {
    engine->gratuitousCycle();
  }
}

bool DoverRunout::feedsSheet() const {
  return false;
}
