#ifndef Pointer_hpp
#define Pointer_hpp


class Pointer {
public:
  virtual ~Pointer() {
  }

  virtual void moveTo(int x, int y) = 0;

  virtual void yieldMouse() = 0;

};


#endif
