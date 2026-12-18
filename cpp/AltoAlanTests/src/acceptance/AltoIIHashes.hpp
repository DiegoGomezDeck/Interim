#ifndef AltoIIHashes_hpp
#define AltoIIHashes_hpp

#include "cpu/Processor.hpp"
#include "display/FrameBuffer.hpp"
#include "hashing/FNV1a.hpp"
#include "memory/XMMainMemory.hpp"


class AltoIIHashes {
private:
  static const int R_COUNT           = 32;
  static const int S_BANKS           = 8;
  static const int TRUE_MEMORY_WORDS = 0177000;

public:
  static void addState(FNV1a& hash, const Processor& processor);

  static unsigned int state(const Processor& processor);

  static unsigned int s(const Processor& processor);

  static unsigned int memory(const XMMainMemory& mainMemory);

  static unsigned int frame(const FrameBuffer& frame);

};


#endif
