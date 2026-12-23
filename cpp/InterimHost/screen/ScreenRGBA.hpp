#ifndef ScreenRGBA_hpp
#define ScreenRGBA_hpp

#include "screen/AltoScreen.hpp"
#include "screen/EightPointsRGBA.hpp"

#include <vector>


class ScreenRGBA {
private:
  static const int WORD_POINTS = 16;

  const AltoScreen* const    _screen;
  const EightPointsRGBA      _eightPoints;
  std::vector<unsigned char> _bytes;

  void paintWord(int x, int y);

  void paintEightPoints(int x, int y, int bits);

public:
  explicit ScreenRGBA(const AltoScreen* screen);

  void paint();

  const unsigned char* bytes() const;

  int byteCount() const;

};


#endif
