#ifndef NoEthernetInterface_hpp
#define NoEthernetInterface_hpp

#include "cpu/EthernetInterface.hpp"


class NoEthernetInterface : public EthernetInterface {
private:
  static const unsigned short UNDRIVEN_BUS = 0177777;

public:
  unsigned short rsnf() const;

  void startf(unsigned short bus);

};


#endif
