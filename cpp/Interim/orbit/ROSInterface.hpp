#ifndef ROSInterface_hpp
#define ROSInterface_hpp


class ROSInterface {
public:
  virtual ~ROSInterface() {
  }

  virtual int statusNibble(int address) const = 0;

};


#endif
