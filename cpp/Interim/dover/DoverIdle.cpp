#include "DoverIdle.hpp"

#include "dover/DoverEngine.hpp"


void DoverIdle::printRequest(DoverEngine* engine) {
  engine->coldStart();
}
