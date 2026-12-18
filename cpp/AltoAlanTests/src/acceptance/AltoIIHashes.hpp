#ifndef AltoIIHashes_hpp
#define AltoIIHashes_hpp

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Processor.hpp"
#include "display/FrameBuffer.hpp"
#include "hashing/FNV1a.hpp"
#include "memory/MainMemory.hpp"


class AltoIIHashes {
private:
  static const int R_COUNT           = 32;
  static const int S_BANKS           = 8;
  static const int TRUE_MEMORY_WORDS = 0177000;
  static const int CONTROL_RAM_WORDS = 1024;
  static const int WORD_BYTES        = 4;
  static const int RSEL_SHIFT        = 27;
  static const int ALUF_SHIFT        = 23;
  static const int BS_SHIFT          = 20;
  static const int F1_SHIFT          = 16;
  static const int F2_SHIFT          = 12;
  static const int LOAD_T_SHIFT      = 11;
  static const int LOAD_L_SHIFT      = 10;

  static unsigned int word(const MicroInstruction& instruction);

public:
  static void addState(FNV1a& hash, const Processor& processor);

  static unsigned int state(const Processor& processor);

  static unsigned int s(const Processor& processor);

  static unsigned int memory(const MainMemory& mainMemory);

  static unsigned int frame(const FrameBuffer& frame);

  static unsigned int controlRAM(const ControlRAM& controlRAM);

};


#endif
