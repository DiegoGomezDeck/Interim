#ifndef BandBuffer_hpp
#define BandBuffer_hpp


class BandBuffer {
public:
  static const int SCANLINES      = 16;
  static const int SCANLINE_WORDS = 256;

private:
  static const int WORDS = SCANLINES * SCANLINE_WORDS;

  unsigned short _words[WORDS];

  static int index(int x, int word);

public:
  BandBuffer();

  unsigned short readAndClear(int x, int word);

};


#endif
