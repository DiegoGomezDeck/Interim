#include "DoverIdle.hpp"

#include "dover/DoverEngine.hpp"


void DoverIdle::printRequest(DoverEngine* engine) {
  engine->coldStart();
}

void DoverIdle::endOfCycle(DoverEngine* engine) {
}

bool DoverIdle::feedsSheet() const {
  return false;
}
