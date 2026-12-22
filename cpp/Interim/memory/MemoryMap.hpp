#ifndef MemoryMap_hpp
#define MemoryMap_hpp


class MemoryMap {
public:
  static const int FIRST_IO_ADDRESS = 0177000;

  static bool isIOAddress(int address);

};


#endif
