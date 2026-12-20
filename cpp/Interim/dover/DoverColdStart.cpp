#include "DoverColdStart.hpp"

#include "dover/DoverEngine.hpp"


void DoverColdStart::printRequest(DoverEngine* engine) {
  engine->requestSheet();
}

void DoverColdStart::endOfCycle(DoverEngine* engine) {
  if (engine->sheetRequested()) {
    engine->innerLoop();
  } else {
    engine->runout();
  }
}

bool DoverColdStart::feedsSheet() const {
  return false;
}
