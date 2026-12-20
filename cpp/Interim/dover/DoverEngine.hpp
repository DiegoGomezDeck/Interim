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
  static const int PRINT_REQUEST    = 1;

  int  _externalCommand1;
  bool _printMode;

public:
  DoverEngine();

  void externalCommand1(int value);

  bool printMode() const;

  unsigned short statusWord(int word) const;

};


#endif
