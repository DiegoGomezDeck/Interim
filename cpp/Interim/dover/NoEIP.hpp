#ifndef NoEIP_hpp
#define NoEIP_hpp

#include "orbit/EIPInterface.hpp"


class NoEIP : public EIPInterface {
public:
  bool slotTake() const;

  int fa() const;

  unsigned short outputData();

};


#endif
