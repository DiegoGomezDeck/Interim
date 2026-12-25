#include "AwaitStep.hpp"

#include "timing/AltoTiming.hpp"

#include <algorithm>
#include <stdexcept>


static const long long LOOK_CYCLES = AltoTiming::CYCLES_PER_SECOND;

AwaitStep::AwaitStep(int station, long long cycles, const std::string& text) :
  _station(station),
  _cycles(cycles),
  _text(text)
{
}

long long AwaitStep::cycles() const {
  return _cycles;
}

void AwaitStep::performOn(OperatedRoom* room) const {
  long long ran = 0;
  runWhile(room, true, "still shows " + quotedText() + " from before the wait", &ran);
  runWhile(room, false, "does not show " + quotedText(), &ran);
}

void AwaitStep::runWhile(OperatedRoom* room, bool isShown, const std::string& complaint, long long* ran) const {
  const std::string alto = "Alto " + std::to_string(_station);
  while (room->shows(_station, _text) == isShown) {
    if (room->isInSwat(_station)) {
      throw std::runtime_error(alto + " is in Swat and " + complaint);
    }
    if (*ran == _cycles) {
      throw std::runtime_error("after " + std::to_string(*ran) + " cycles " + alto + " " + complaint);
    }
    const long long turn = std::min(LOOK_CYCLES, _cycles - *ran);
    room->runFor(turn);
    *ran += turn;
  }
}

std::string AwaitStep::quotedText() const {
  return "\"" + _text + "\"";
}
