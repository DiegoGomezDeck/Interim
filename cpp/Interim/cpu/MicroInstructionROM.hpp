#ifndef MicroInstructionROM_hpp
#define MicroInstructionROM_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/MicrocodePROMs.hpp"
#include "cpu/PROMImages.hpp"


class MicroInstructionROM : public MicroInstructionMemory {
private:
  static const int          WORDS       = 1024;
  static const int          WORD_BITS   = 32;
  static const int          NIBBLE_BITS = 4;
  static const unsigned int NIBBLE      = 0xFu;

  unsigned int            _words[WORDS];
  const MicroInstruction* _instructions[WORDS];

  void assemble(const PROMImages* proms, const MicrocodePROMs* microcodePROMs);

  void load(const PROMImages* proms, const MicrocodePROMs* microcodePROMs, int prom);

public:
  explicit MicroInstructionROM(const PROMImages* proms);

  MicroInstructionROM(const PROMImages* proms, const MicrocodePROMs* microcodePROMs);

  ~MicroInstructionROM();

  unsigned int word(int address) const;

  const MicroInstruction& read(int address) const;

};


#endif
