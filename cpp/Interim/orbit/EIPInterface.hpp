#ifndef EIPInterface_hpp
#define EIPInterface_hpp


class EIPInterface {
public:
  virtual ~EIPInterface() {
  }

  virtual bool slotTake() const = 0;

  virtual int fa() const = 0;

  virtual unsigned short outputData() = 0;

};


#endif
