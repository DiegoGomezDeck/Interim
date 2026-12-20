#ifndef OrbitEIP_hpp
#define OrbitEIP_hpp

#include "orbit/EIPInterface.hpp"

class OrbitController;


class OrbitEIP : public EIPInterface {
private:
  OrbitController* _controller;

public:
  OrbitEIP();

  void connect(OrbitController* controller);

  bool slotTake() const;

  int fa() const;

  unsigned short outputData();

};


#endif
