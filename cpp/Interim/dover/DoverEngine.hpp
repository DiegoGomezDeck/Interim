#ifndef DoverEngine_hpp
#define DoverEngine_hpp

#include "dover/PrintingEngine.hpp"


class DoverEngine : public PrintingEngine {
private:
  static const int LS4              = 0200;
  static const int LASER_ON         = 020;
  static const int READY_TEMP       = 04;
  static const int AC_MONITOR       = 02000;
  static const int LS24_AND_LS31    = 04;
  static const int SPECIAL_0_TO_15  = 8;
  static const int SPECIAL_16_TO_31 = 9;

public:
  unsigned short statusWord(int word) const;

};


#endif
