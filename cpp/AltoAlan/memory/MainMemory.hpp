#ifndef MainMemory_hpp
#define MainMemory_hpp

#include "memory/IOArea.hpp"


class MainMemory {
private:
  static const int FIRST_IO_ADDRESS  = 0177000;
  static const int TRUE_MEMORY_WORDS = FIRST_IO_ADDRESS;

  IOArea* const  _ioArea;
  unsigned short _words[TRUE_MEMORY_WORDS];

  static bool isIOArea(int address);

public:
  explicit MainMemory(IOArea* ioArea);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

};


#endif
