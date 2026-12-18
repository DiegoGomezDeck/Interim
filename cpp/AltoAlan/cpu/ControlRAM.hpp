#ifndef ControlRAM_hpp
#define ControlRAM_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "words/Word16Field.hpp"


class ControlRAM : public MicroInstructionMemory {
private:
  static const int          WORDS             = 1024;
  static const int          HALFWORD_BITS     = 16;
  static const unsigned int F1_HIGH_ORDER_BIT = 0x00080000u;
  static const unsigned int F2_HIGH_ORDER_BIT = 0x00008000u;
  static const unsigned int LOAD_L_BIT        = 0x00000400u;
  static const unsigned int INVERTED_BITS     = F1_HIGH_ORDER_BIT | F2_HIGH_ORDER_BIT | LOAD_L_BIT;
  static const Word16Field  RAM_OR_ROM;
  static const Word16Field  HALFSEL;
  static const Word16Field  WORD_ADDRESS;

  unsigned int            _words[WORDS];
  const MicroInstruction* _instructions[WORDS];
  bool                    _selectsROM;
  int                     _address;
  bool                    _readsHighHalf;

public:
  ControlRAM();

  ~ControlRAM();

  void loadAddress(unsigned short aluOutput);

  unsigned short readHalfword(const MicroInstructionMemory* rom0, int mpc) const;

  void write(unsigned short high, unsigned short low);

  const MicroInstruction& read(int address) const;

};


#endif
