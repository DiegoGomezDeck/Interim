#include "DoverColdStart.hpp"

#include "dover/DoverEngine.hpp"


void DoverColdStart::printRequest(DoverEngine* engine) {
  engine->coldStart();
}
