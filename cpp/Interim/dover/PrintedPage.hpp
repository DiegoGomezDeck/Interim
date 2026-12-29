#ifndef PrintedPage_hpp
#define PrintedPage_hpp

#include "orbit/BandBuffer.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class PrintedPage {
public:
  static const int SCANLINES      = 3500;
  static const int SCANLINE_WORDS = BandBuffer::SCANLINE_WORDS;

private:
  static const int WORDS = SCANLINES * SCANLINE_WORDS;

  unsigned short _words[WORDS];
  int            _bitsPerInch;

public:
  PrintedPage();

  PrintedPage(const PrintedPage& other);

  void clear();

  unsigned short word(int scanLine, int word) const;

  void setWord(int scanLine, int word, unsigned short value);

  int bitsPerInch() const;

  void setBitsPerInch(int bitsPerInch);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
