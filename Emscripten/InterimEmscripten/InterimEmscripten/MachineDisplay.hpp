#ifndef MachineDisplay_hpp
#define MachineDisplay_hpp


class MachineDisplay {
public:
  virtual ~MachineDisplay() {
  }

  virtual void show() = 0;

};


#endif
