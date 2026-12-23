#ifndef AltoScreenFake_hpp
#define AltoScreenFake_hpp

#include "screen/AltoScreen.hpp"


class AltoScreenFake : public AltoScreen {
public:
  static const int WIDTH          = 20;
  static const int HEIGHT         = 3;
  static const int SCANLINE_WORDS = 2;

private:
  unsigned short _words[HEIGHT][SCANLINE_WORDS];
  mutable int    _wordsRead;

public:
  AltoScreenFake() :
    _words(),
    _wordsRead(0)
  {
  }

  int width() const override {
    return WIDTH;
  }

  int height() const override {
    return HEIGHT;
  }

  int scanlineWords() const override {
    return SCANLINE_WORDS;
  }

  unsigned short word(int scanline, int word) const override {
    _wordsRead++;
    return _words[scanline][word];
  }

  int wordsRead() const {
    return _wordsRead;
  }

  void draw(int scanline, int word, unsigned short bits) {
    _words[scanline][word] = bits;
  }

};


#endif
