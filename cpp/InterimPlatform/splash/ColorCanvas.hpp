#ifndef ColorCanvas_hpp
#define ColorCanvas_hpp

#include "panels/PageRect.hpp"

#include <vector>


class ColorCanvas {
private:
  static const int CHANNELS = 3;

  int                        _width;
  int                        _top;
  int                        _height;
  std::vector<unsigned char> _rows;

  size_t indexOf(int x, int y) const;

public:
  ColorCanvas(int width, int top, int height);

  int firstColumnOf(const PageRect& rect) const;

  int lastColumnOf(const PageRect& rect) const;

  int firstRowOf(const PageRect& rect) const;

  int lastRowOf(const PageRect& rect) const;

  void blend(int x, int y, int color, double coverage);

  int colorAt(int x, int y) const;

  const std::vector<unsigned char>& rows() const;

};


#endif
