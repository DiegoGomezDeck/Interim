#ifndef SplashPainter_hpp
#define SplashPainter_hpp

#include "images/PNGPicture.hpp"
#include "room/DrawnBox.hpp"
#include "splash/ColorCanvas.hpp"
#include "splash/RoundedShape.hpp"

#include <vector>


class SplashPainter {
private:
  double      _scale;
  ColorCanvas _canvas;

  PageRect scaled(const PageRect& rect) const;

  void fill(const RoundedShape& shape, int color);

  void paintShadow(const DrawnBox& shadow);

  void paintBox(const DrawnBox& box);

public:
  SplashPainter(double scale, int width, int top, int height);

  void paint(const std::vector<DrawnBox>& boxes);

  void stamp(const PNGPicture& picture, const PageRect& place, int color);

  const ColorCanvas& canvas() const;

};


#endif
