#include "LaneTurns.hpp"


LaneTurns::LaneTurns(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, MillisClock* clock) :
  _cableLane(cableLaneOf(lane, cycled, clock)),
  _turns(turnTakersOf(_cableLane.get(), stepped))
{
}

std::unique_ptr<CableLane> LaneTurns::cableLaneOf(const RoomLane& lane, const std::vector<CycledMachine*>& cycled, MillisClock* clock) {
  if (!lane.isOnTheRoomCable()) {
    return nullptr;
  }
  return std::make_unique<CableLane>(cycled, clock);
}

std::vector<SteppedMachine*> LaneTurns::turnTakersOf(CableLane* cableLane, const std::vector<SteppedMachine*>& stepped) {
  if (cableLane == nullptr) {
    return stepped;
  }
  return { cableLane };
}

void LaneTurns::step() {
  _turns.step();
}

bool LaneTurns::isOver() const {
  return _turns.isOver();
}

void LaneTurns::awaitSilence() {
  if (_cableLane != nullptr) {
    _cableLane->awaitSilence();
  }
}
