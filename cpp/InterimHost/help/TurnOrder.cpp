#include "TurnOrder.hpp"


TurnOrder::TurnOrder(const std::vector<int>& machines) :
  _machines(machines)
{
}

int TurnOrder::size() const {
  return (int) _machines.size();
}

std::optional<int> TurnOrder::turnOf(int machine, int current) const {
  std::optional<int> last;
  for (int turn = 0; turn < size(); turn++) {
    if (_machines.at((size_t) turn) == machine) {
      last = turn;
      if (turn >= current) {
        return turn;
      }
    }
  }
  return last;
}
