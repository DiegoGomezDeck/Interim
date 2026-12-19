#ifndef NoEthernetInterface_hpp
#define NoEthernetInterface_hpp

#include "cpu/EthernetInterface.hpp"


class NoEthernetInterface : public EthernetInterface {
public:
  unsigned short rsnf() const;

  void startf(unsigned short bus);

};


#endif
