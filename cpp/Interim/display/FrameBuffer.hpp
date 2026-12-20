#ifndef FrameBuffer_hpp
#define FrameBuffer_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class FrameBuffer {
public:
  static const int WIDTH          = 606;
  static const int HEIGHT         = 808;
  static const int SCANLINE_WORDS = 38;

private:
  static const int            WORD_BITS    = 16;
  static const int            WORDS        = HEIGHT * SCANLINE_WORDS;
  static const unsigned short BLACK        = 0177777;
  static const unsigned short LEFTMOST_BIT = 0100000;
  static const int            HALF_BITS    = 8;
  static const int            LOW_HALF     = 0377;
  static const int            BIT_PAIR     = 3;

  unsigned short _words[WORDS];

  static int index(int scanline, int word);

  static unsigned short stretch(int half);

  void merge(int scanline, int word, unsigned short bits, bool inverse);

public:
  FrameBuffer();

  unsigned short word(int scanline, int word) const;

  bool isBlack(int x, int y) const;

  void drawWord(int scanline, int word, unsigned short black);

  void drawLowResWord(int scanline, int word, unsigned short black);

  void drawCursor(int scanline, int x, unsigned short cursor, bool inverse);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
