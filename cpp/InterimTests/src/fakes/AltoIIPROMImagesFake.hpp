#ifndef AltoIIPROMImagesFake_hpp
#define AltoIIPROMImagesFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "fakes/PROMImagesFake.hpp"


class AltoIIPROMImagesFake {
private:
  static const int          MICROCODE_WORDS = 1024;
  static const int          CONSTANT_WORDS  = 256;
  static const int          DISPATCH_WORDS  = 256;
  static const unsigned int ERASED          = 0;
  static const unsigned int ALL_NIBBLE_BITS = 017;
  static const int          WORD_ZERO       = MICROCODE_WORDS - 1;
  static const unsigned int ERASED_F1_TO_14 = 013;
  static const int          NIBBLE_BITS     = 4;
  static const int          MICROCODE_PROMS = 8;
  static const unsigned int EVERY_NIBBLE    = 0x11111111u;

  static PROMImagesFake withMicrocodeNibbles(unsigned int nibble) {
    return withMicrocodeWord(nibble * EVERY_NIBBLE);
  }

  static PROMImagesFake withMicrocodeWord(unsigned int word) {
    const char* const microcodePROMs[MICROCODE_PROMS] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
    const char* const constantPROMs[]                 = { "C0", "C1", "C2", "C3" };
    PROMImagesFake    proms;
    for (int prom = 0; prom < MICROCODE_PROMS; prom++) {
      const unsigned int nibble = (word >> (NIBBLE_BITS * (MICROCODE_PROMS - 1 - prom))) & ALL_NIBBLE_BITS;
      proms.erase(microcodePROMs[prom], MICROCODE_WORDS);
      for (int address = 0; address < MICROCODE_WORDS; address++) {
        proms.store(microcodePROMs[prom], address, nibble);
      }
    }
    for (const char* prom : constantPROMs) {
      proms.erase(prom, CONSTANT_WORDS);
    }
    proms.erase("ACSOURCE.NEW", DISPATCH_WORDS);
    return proms;
  }

public:
  static PROMImagesFake running() {
    return withMicrocodeNibbles(ALL_NIBBLE_BITS);
  }

  static PROMImagesFake repeating(unsigned int microInstruction) {
    return withMicrocodeWord(~(microInstruction ^ MicroInstruction::INVERTED_BITS));
  }

  static PROMImagesFake refusing() {
    PROMImagesFake proms = withMicrocodeNibbles(ERASED);
    proms.store("U63", WORD_ZERO, ERASED_F1_TO_14);
    return proms;
  }

};


#endif
