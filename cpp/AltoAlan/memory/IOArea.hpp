#ifndef IOArea_hpp
#define IOArea_hpp


class IOArea {
public:
  virtual ~IOArea() {
  }

  virtual unsigned short read(int address) const = 0;

  virtual void write(int address, unsigned short word) = 0;

};


#endif
