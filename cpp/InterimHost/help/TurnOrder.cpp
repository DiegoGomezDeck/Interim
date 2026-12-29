#include "TurnOrder.hpp"

#include "SharedConversions.hpp"


TurnOrder::TurnOrder(const std::vector<int>& machines) :
  _machines(machines)
{
}

int TurnOrder::size() const {
  return SharedConversions::toInt(_machines.size());
}

std::optional<int> TurnOrder::turnOf(int machine, int current) const {
  std::optional<int> last;
  for (int turn = 0; turn < size(); turn++) {
    if (_machines.at(SharedConversions::toIndex(turn)) == machine) {
      last = turn;
      if (turn >= current) {
        return turn;
      }
    }
  }
  return last;
}
