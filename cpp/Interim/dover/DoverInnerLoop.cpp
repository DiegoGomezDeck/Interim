#include "DoverInnerLoop.hpp"

#include "dover/DoverEngine.hpp"


void DoverInnerLoop::printRequest(DoverEngine* engine) {
  engine->requestSheet();
}

void DoverInnerLoop::endOfCycle(DoverEngine* engine) {
}

bool DoverInnerLoop::feedsSheet() const {
  return true;
}
