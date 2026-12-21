#ifndef BandBuffer_hpp
#define BandBuffer_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class BandBuffer {
public:
  static const int SCANLINES      = 16;
  static const int SCANLINE_WORDS = 256;
  static const int WORD_BITS      = 16;
  static const int SCANLINE_BITS  = SCANLINE_WORDS * WORD_BITS;

private:
  static const int WORDS        = SCANLINES * SCANLINE_WORDS;
  static const int BIT_IN_WORD  = 017;
  static const int LEFTMOST_BIT = 0100000;

  unsigned short _words[WORDS];

  static int index(int x, int word);

public:
  BandBuffer();

  unsigned short readAndClear(int x, int word);

  void setBit(int x, int y, bool bit);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
