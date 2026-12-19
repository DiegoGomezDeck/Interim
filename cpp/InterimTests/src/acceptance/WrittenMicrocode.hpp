#ifndef WrittenMicrocode_hpp
#define WrittenMicrocode_hpp

#include "cpu/ControlRAM.hpp"

#include <vector>


class WrittenMicrocode {
private:
  static const int          CONTROL_RAM_WORDS = 1024;
  static const int          HALFWORD_BITS     = 16;
  static const unsigned int HALFWORD_MASK     = 0177777;
  static const unsigned int WRTRAM_INVERTED   = 0x00088400u;

public:
  static std::vector<unsigned short> halfwords(const ControlRAM& controlRAM);

  static int writtenWords(const ControlRAM& controlRAM);

};


#endif
