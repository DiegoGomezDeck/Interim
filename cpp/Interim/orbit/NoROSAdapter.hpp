#ifndef NoROSAdapter_hpp
#define NoROSAdapter_hpp

#include "orbit/ROSInterface.hpp"


class NoROSAdapter : public ROSInterface {
private:
  static const int NO_STATUS = 0;

public:
  void command(unsigned short word);

  int statusNibble(int address) const;

};


#endif
