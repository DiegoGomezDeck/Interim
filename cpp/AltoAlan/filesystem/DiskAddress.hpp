#ifndef DiskAddress_hpp
#define DiskAddress_hpp

#include "words/Word16Field.hpp"


class DiskAddress {
private:
  static const int HEADS         = 2;
  static const int TRACK_SECTORS = 12;

  static const Word16Field SECTOR;
  static const Word16Field CYLINDER;
  static const Word16Field HEAD;

  const int _cylinder;
  const int _head;
  const int _sector;

public:
  DiskAddress(int cylinder, int head, int sector);

  static DiskAddress fromRDA(unsigned short rda);

  static DiskAddress fromVDA(int vda);

  int cylinder() const;

  int head() const;

  int sector() const;

  int vda() const;

};


#endif
