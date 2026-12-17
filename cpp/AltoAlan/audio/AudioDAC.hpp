#ifndef AudioDAC_hpp
#define AudioDAC_hpp

#include "memory/IOArea.hpp"


class AudioDAC : public IOArea {
private:
  IOArea* const _devices;

public:
  explicit AudioDAC(IOArea* devices);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

};


#endif
