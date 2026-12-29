#ifndef DiskAddress_hpp
#define DiskAddress_hpp

#include "words/Word16Field.hpp"


class DiskAddress {
public:
  static const int HEADS          = 2;
  static const int TRACK_SECTORS  = 12;
  static const int CYLINDER_PAGES = HEADS * TRACK_SECTORS;

private:
  static const Word16Field SECTOR;
  static const Word16Field CYLINDER;
  static const Word16Field HEAD;

  int _cylinder;
  int _head;
  int _sector;

public:
  DiskAddress(int cylinder, int head, int sector);

  static DiskAddress fromRDA(unsigned short rda);

  static DiskAddress fromVDA(int vda);

  static int cylinderOf(unsigned short rda);

  static int headOf(unsigned short rda);

  static int vdaOf(int cylinder, int head, int sector);

  int cylinder() const;

  int head() const;

  int sector() const;

  int vda() const;

};


#endif
