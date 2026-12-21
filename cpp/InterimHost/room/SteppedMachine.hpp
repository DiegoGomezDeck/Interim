#ifndef SteppedMachine_hpp
#define SteppedMachine_hpp


class SteppedMachine {
public:
  virtual ~SteppedMachine() {
  }

  virtual void step() = 0;

  virtual bool isHalted() const = 0;

};


#endif
