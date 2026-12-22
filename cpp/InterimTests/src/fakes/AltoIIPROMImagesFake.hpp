#ifndef AltoIIPROMImagesFake_hpp
#define AltoIIPROMImagesFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/PROMImagesFake.hpp"


class AltoIIPROMImagesFake {
private:
  static const int          MICROCODE_WORDS = 1024;
  static const int          CONSTANT_WORDS  = 256;
  static const int          DISPATCH_WORDS  = 256;
  static const unsigned int ALL_NIBBLE_BITS = 017;
  static const unsigned int F2_17           = MicroWords::f2(SpecialFunction2::TASK_SPECIFIC_17);
  static const int          NIBBLE_BITS     = 4;
  static const int          MICROCODE_PROMS = 8;
  static const unsigned int EVERY_NIBBLE    = 0x11111111u;

  static constexpr const char* MICROCODE_PROM_NAMES[MICROCODE_PROMS] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };

  static PROMImagesFake withMicrocodeNibbles(unsigned int nibble) {
    return withMicrocodeWord(nibble * EVERY_NIBBLE);
  }

  static unsigned int imageOf(unsigned int microInstruction) {
    return ~(microInstruction ^ MicroInstruction::INVERTED_BITS);
  }

  static int promAddressOf(int address) {
    return ~address & (MICROCODE_WORDS - 1);
  }

  static void storeMicrocodeWord(PROMImagesFake* proms, int address, unsigned int word) {
    for (int prom = 0; prom < MICROCODE_PROMS; prom++) {
      proms->store(MICROCODE_PROM_NAMES[prom], address, (word >> (NIBBLE_BITS * (MICROCODE_PROMS - 1 - prom))) & ALL_NIBBLE_BITS);
    }
  }

  static PROMImagesFake withMicrocodeWord(unsigned int word) {
    const char* const constantPROMs[] = { "C0", "C1", "C2", "C3" };
    PROMImagesFake    proms;
    for (const char* prom : MICROCODE_PROM_NAMES) {
      proms.erase(prom, MICROCODE_WORDS);
    }
    for (int address = 0; address < MICROCODE_WORDS; address++) {
      storeMicrocodeWord(&proms, address, word);
    }
    for (const char* prom : constantPROMs) {
      proms.erase(prom, CONSTANT_WORDS);
    }
    proms.erase("ACSOURCE.OLD", DISPATCH_WORDS);
    return proms;
  }

public:
  static PROMImagesFake running() {
    return withMicrocodeNibbles(ALL_NIBBLE_BITS);
  }

  static PROMImagesFake repeating(unsigned int microInstruction) {
    return withMicrocodeWord(imageOf(microInstruction));
  }

  static PROMImagesFake holding(const MicroInstructionMemory& microcode) {
    PROMImagesFake proms = running();
    for (int address = 0; address < MICROCODE_WORDS; address++) {
      storeMicrocodeWord(&proms, promAddressOf(address), imageOf(microcode.read(address).word()));
    }
    return proms;
  }

  static PROMImagesFake refusing() {
    return repeating(F2_17);
  }

};


#endif
