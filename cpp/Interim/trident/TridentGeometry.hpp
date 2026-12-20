#ifndef TridentGeometry_hpp
#define TridentGeometry_hpp

#include "disk/DiskRecord.hpp"


class TridentGeometry {
public:
  static const int HEADER_WORDS = 2;
  static const int LABEL_WORDS  = 10;
  static const int DATA_WORDS   = 1024;

  static const TridentGeometry T80;
  static const TridentGeometry T300;

private:
  int _cylinders;
  int _heads;
  int _sectors;

public:
  TridentGeometry(int cylinders, int heads, int sectors);

  static int wordsOf(DiskRecord record);

  int cylinders() const;

  int heads() const;

  int sectors() const;

  int sectorIndex(int cylinder, int head, int sector) const;

  int sectorCount() const;

};


#endif
