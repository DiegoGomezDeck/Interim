#ifndef DisplayFIFO_hpp
#define DisplayFIFO_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class DisplayFIFO {
private:
  static const int RAM_WORDS  = 16;
  static const int FULL_WORDS = 12;

  unsigned short _ram[RAM_WORDS];
  int            _readAddress;
  int            _writeAddress;

  int count() const;

public:
  DisplayFIFO();

  bool isEmpty() const;

  bool isFull() const;

  void load(unsigned short word);

  unsigned short take();

  void clear();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
