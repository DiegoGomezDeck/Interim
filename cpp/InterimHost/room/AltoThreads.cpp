#include "AltoThreads.hpp"

#include "ethernet/OrderedEthernetTurns.hpp"

#include <algorithm>
#include <utility>


AltoThreads::AltoThreads(int threads, const std::function<void()>& prepareHelper) :
  _stations(nullptr),
  _cycles(0),
  _toTake(0),
  _toEnd(0),
  _over(false),
  _failing(),
  _failure(),
  _turnStarts(),
  _turnEnds(),
  _helpers()
{
  for (int helper = 1; helper < threads; helper++) {
    _helpers.emplace_back([this, prepareHelper]() {
      prepareHelper();
      help();
    });
  }
}

AltoThreads::~AltoThreads() {
  _over = true;
  _turnStarts.ring();
  for (std::thread& helper : _helpers) {
    helper.join();
  }
}

int AltoThreads::countFor(int altos) {
  const int processors = std::max(1, (int) std::thread::hardware_concurrency());
  return std::min(altos, processors);
}

int AltoThreads::size() const {
  return (int) _helpers.size() + 1;
}

void AltoThreads::take(EthernetStations* stations, int cycles) {
  if (_helpers.empty()) {
    OrderedEthernetTurns().take(stations, cycles);
    return;
  }
  const long long turnsEnded = _turnEnds.rings();
  _stations                  = stations;
  _cycles                    = cycles;
  _toEnd                     = stations->size();
  _toTake                    = stations->size();
  _turnStarts.ring();
  takeWhatIsLeft();
  _turnEnds.awaitRingAfter(turnsEnded);
  rethrowFailure();
}

void AltoThreads::help() {
  for (long long turn = _turnStarts.rings(); !_over; turn = _turnStarts.rings()) {
    takeWhatIsLeft();
    _turnStarts.awaitRingAfter(turn);
  }
}

void AltoThreads::takeWhatIsLeft() {
  for (int left = _toTake--; left > 0; left = _toTake--) {
    takeTurn(left - 1);
  }
}

void AltoThreads::takeTurn(int station) {
  try {
    _stations->takeTurn(station, _cycles);
  }
  catch (...) {
    const std::lock_guard<std::mutex> locked(_failing);
    _failure = std::current_exception();
  }
  if (--_toEnd == 0) {
    _turnEnds.ring();
  }
}

void AltoThreads::rethrowFailure() {
  if (_failure != nullptr) {
    std::rethrow_exception(std::exchange(_failure, nullptr));
  }
}
