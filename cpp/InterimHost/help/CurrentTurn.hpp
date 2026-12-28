#ifndef CurrentTurn_hpp
#define CurrentTurn_hpp

#include "help/TurnOrder.hpp"

#include <optional>


class CurrentTurn {
private:
  const TurnOrder _order;
  int             _number;

public:
  explicit CurrentTurn(const TurnOrder& order);

  int number() const;

  void goTo(int turn);

  std::optional<int> of(int machine) const;

};


#endif
