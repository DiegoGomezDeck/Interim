#ifndef ScreenRGBA_hpp
#define ScreenRGBA_hpp

#include "screen/AltoScreen.hpp"

#include <vector>


class ScreenRGBA {
private:
  static const int            RGBA_BYTES   = 4;
  static const int            WORD_POINTS  = 16;
  static const unsigned short LEFTMOST_BIT = 0100000;
  static const unsigned char  BLACK        = 0;
  static const unsigned char  WHITE        = 255;
  static const unsigned char  OPAQUE       = 255;

  const AltoScreen* const    _screen;
  std::vector<unsigned char> _bytes;

  bool isBlack(int x, int y) const;

  void paintPoint(int x, int y, unsigned char shade);

public:
  explicit ScreenRGBA(const AltoScreen* screen);

  void paint();

  const unsigned char* bytes() const;

  int byteCount() const;

};


#endif
