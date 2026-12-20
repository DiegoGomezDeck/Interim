#ifndef DiabloModel44_hpp
#define DiabloModel44_hpp

#include "disk/DiabloModel.hpp"


class DiabloModel44 : public DiabloModel {
private:
  static const long long SECTOR_NANOSECONDS = 2083333;
  static const long long WORD_NANOSECONDS   = 5800;
  static const int       CYLINDERS          = 406;

public:
  static const int WORD_TIMES = 359;

  long long sectorNanoseconds() const;

  long long wordNanoseconds() const;

  int wordTimes() const;

  int cylinders() const;

};


#endif
