#ifndef MicroInstructionMemoryFake_hpp
#define MicroInstructionMemoryFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"

#include <map>


class MicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int NO_OPERATION = 0;

  const MicroInstruction                _elsewhere;
  std::map<int, const MicroInstruction> _instructions;
  mutable int                           _lastRead;

public:
  explicit MicroInstructionMemoryFake(unsigned int elsewhere = NO_OPERATION) :
    _elsewhere(elsewhere),
    _instructions(),
    _lastRead(-1)
  {
  }

  int lastRead() const {
    return _lastRead;
  }

  void store(int address, unsigned int word) {
    _instructions.erase(address);
    _instructions.emplace(address, MicroInstruction(word));
  }

  const MicroInstruction& read(int address) const override {
    _lastRead = address;
    const std::map<int, const MicroInstruction>::const_iterator found = _instructions.find(address);
    return found == _instructions.end() ? _elsewhere : found->second;
  }
};


#endif
