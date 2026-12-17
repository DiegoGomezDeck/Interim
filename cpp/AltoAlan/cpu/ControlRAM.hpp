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
  static const Word16Field  WORD_ADDRESS;

  unsigned int            _words[WORDS];
  const MicroInstruction* _instructions[WORDS];
  int                     _address;

  static unsigned int microInstructionWord(unsigned short high, unsigned short low);

public:
  ControlRAM();

  ~ControlRAM();

  void loadAddress(unsigned short aluOutput);

  void write(unsigned short high, unsigned short low);

  const MicroInstruction& read(int address) const;

};


#endif
