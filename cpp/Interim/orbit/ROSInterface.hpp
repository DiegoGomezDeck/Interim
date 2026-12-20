#ifndef ROSInterface_hpp
#define ROSInterface_hpp


class ROSInterface {
public:
  virtual ~ROSInterface() {
  }

  virtual void command(unsigned short word) = 0;

  virtual int statusNibble(int address) const = 0;

};


#endif
