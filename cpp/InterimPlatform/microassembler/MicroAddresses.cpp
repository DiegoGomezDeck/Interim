#include "MicroAddresses.hpp"

#include "microassembler/MicrocodeError.hpp"
#include "microcode/Tasks.hpp"


static const int ALONE = 1;
static const int PAIR  = 2;

MicroAddresses::MicroAddresses(const Microprogram& program) :
  _addresses(program.steps().size(), -1),
  _isTaken((size_t) COUNT, false)
{
  placeTasks(program);
  placeBranches(program);
  placeRest(program);
}

int MicroAddresses::addressOf(int step) const {
  return _addresses[(size_t) step];
}

void MicroAddresses::place(int step, int address) {
  _addresses[(size_t) step]  = address;
  _isTaken[(size_t) address] = true;
}

void MicroAddresses::placeTasks(const Microprogram& program) {
  for (size_t step = 0; step < program.steps().size(); step++) {
    if (program.steps()[step].startsTask()) {
      place((int) step, (int) program.steps()[step].task());
    }
  }
}

void MicroAddresses::placeBranches(const Microprogram& program) {
  for (size_t step = 0; step < program.steps().size(); step++) {
    if (program.steps()[step].hasTwoTargets()) {
      placeNeighbours(program.steps()[step], program.successorsOf((int) step));
    }
  }
}

void MicroAddresses::placeNeighbours(const MicroStep& branch, const std::vector<int>& targets) {
  const int whenFalse = addressOf(targets[0]);
  const int whenTrue  = addressOf(targets[1]);
  if (whenFalse == NOWHERE && whenTrue == NOWHERE && targets[0] != targets[1]) {
    const int address = firstFree(PAIR, PAIR, branch);
    place(targets[0], address);
    place(targets[1], address + 1);
  } else if (whenFalse % PAIR != 0 || whenTrue != whenFalse + 1) {
    throw MicrocodeError(branch.line(), branch.targets()[0] + "|" + branch.targets()[1] + " cannot be neighbours, as one of them already has another address");
  }
}

void MicroAddresses::placeRest(const Microprogram& program) {
  for (size_t step = 0; step < program.steps().size(); step++) {
    if (addressOf((int) step) == NOWHERE) {
      place((int) step, firstFree(ALONE, ALONE, program.steps()[step]));
    }
  }
}

int MicroAddresses::firstFree(int count, int step, const MicroStep& needing) const {
  for (int address = Tasks::COUNT; address < COUNT; address += step) {
    if (!_isTaken[(size_t) address] && !_isTaken[(size_t) (address + count - 1)]) {
      return address;
    }
  }
  throw MicrocodeError(needing.line(), "the ROM has no room for one more microinstruction");
}
