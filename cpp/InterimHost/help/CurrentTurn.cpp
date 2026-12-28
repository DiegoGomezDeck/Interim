#include "CurrentTurn.hpp"


CurrentTurn::CurrentTurn(const TurnOrder& order) :
  _order(order),
  _number(0)
{
}

int CurrentTurn::number() const {
  return _number;
}

void CurrentTurn::goTo(int turn) {
  _number = turn;
}

std::optional<int> CurrentTurn::of(int machine) const {
  return _order.turnOf(machine, _number);
}
