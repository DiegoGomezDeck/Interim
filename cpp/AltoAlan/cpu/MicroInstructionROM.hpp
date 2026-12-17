#ifndef MicroInstructionROM_hpp
#define MicroInstructionROM_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/PROMImages.hpp"

#include <string>


class MicroInstructionROM : public MicroInstructionMemory {
private:
  static const int          WORDS             = 1024;
  static const int          WORD_BITS         = 32;
  static const int          NIBBLE_BITS       = 4;
  static const unsigned int NIBBLE            = 0xFu;
  static const unsigned int F1_HIGH_ORDER_BIT = 0x00080000u;
  static const unsigned int F2_HIGH_ORDER_BIT = 0x00008000u;
  static const unsigned int LOAD_L_BIT        = 0x00000400u;
  static const int          BITS_0_TO_3       = 0;
  static const int          BITS_4_TO_7       = 4;
  static const int          BITS_8_TO_11      = 8;
  static const int          BITS_12_TO_15     = 12;
  static const int          BITS_16_TO_19     = 16;
  static const int          BITS_20_TO_23     = 20;
  static const int          BITS_24_TO_27     = 24;
  static const int          BITS_28_TO_31     = 28;

  unsigned int            _words[WORDS];
  const MicroInstruction* _instructions[WORDS];

  void load(const PROMImages* proms, const std::string& prom, int firstBit);

  static int promAddress(int address);

public:
  explicit MicroInstructionROM(const PROMImages* proms);

  ~MicroInstructionROM();

  unsigned int word(int address) const;

  const MicroInstruction& read(int address) const;

};


#endif
