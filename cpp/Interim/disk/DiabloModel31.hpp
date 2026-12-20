#ifndef DiabloModel31_hpp
#define DiabloModel31_hpp

#include "disk/DiabloModel.hpp"


class DiabloModel31 : public DiabloModel {
private:
  static const long long SECTOR_NANOSECONDS = 3333333;
  static const int       WORD_TIMES         = 347;
  static const long long WORD_NANOSECONDS   = SECTOR_NANOSECONDS / WORD_TIMES;

public:
  long long sectorNanoseconds() const;

  long long wordNanoseconds() const;

  int wordTimes() const;

};


#endif
