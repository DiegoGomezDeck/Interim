#ifndef MachineTurns_hpp
#define MachineTurns_hpp

#include "room/SteppedMachine.hpp"

#include <vector>


class MachineTurns {
private:
  const std::vector<SteppedMachine*> _machines;

public:
  explicit MachineTurns(const std::vector<SteppedMachine*>& machines);

  void step();

  bool isOver() const;

};


#endif
