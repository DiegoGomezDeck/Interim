#include "WrittenMicrocode.hpp"


std::vector<unsigned short> WrittenMicrocode::halfwords(const ControlRAM& controlRAM) {
  std::vector<unsigned short> halfwords;
  for (int address = 0; address < CONTROL_RAM_WORDS; address++) {
    const unsigned int given = controlRAM.read(address).word() ^ WRTRAM_INVERTED;
    halfwords.push_back((unsigned short) (given >> HALFWORD_BITS));
    halfwords.push_back((unsigned short) (given & HALFWORD_MASK));
  }
  return halfwords;
}

int WrittenMicrocode::writtenWords(const ControlRAM& controlRAM) {
  int written = 0;
  for (int address = 0; address < CONTROL_RAM_WORDS; address++) {
    written += controlRAM.read(address).word() == 0 ? 0 : 1;
  }
  return written;
}
