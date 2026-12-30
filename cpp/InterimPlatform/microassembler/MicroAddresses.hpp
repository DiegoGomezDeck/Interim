#ifndef MicroAddresses_hpp
#define MicroAddresses_hpp

#include "microassembler/Microprogram.hpp"

#include <vector>


class MicroAddresses {
private:
  static const int NOWHERE = -1;

  std::vector<int>  _addresses;
  std::vector<bool> _isTaken;

  void place(int step, int address);

  void placeTasks(const Microprogram& program);

  void placeBranches(const Microprogram& program);

  void placeNeighbours(const MicroStep& branch, const std::vector<int>& targets);

  void placeRest(const Microprogram& program);

  int firstFree(int count, int step, const MicroStep& needing) const;

public:
  static const int COUNT = 1024;

  explicit MicroAddresses(const Microprogram& program);

  int addressOf(int step) const;

};


#endif
