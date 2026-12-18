#ifndef DispatchMemory_hpp
#define DispatchMemory_hpp


class DispatchMemory {
public:
  virtual ~DispatchMemory() {
  }

  virtual int read(int address) const = 0;

};


#endif
