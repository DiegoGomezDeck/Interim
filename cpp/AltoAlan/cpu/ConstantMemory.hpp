#ifndef ConstantMemory_hpp
#define ConstantMemory_hpp


class ConstantMemory {
public:
  virtual ~ConstantMemory() {
  }

  virtual unsigned short read(int address) const = 0;

};


#endif
