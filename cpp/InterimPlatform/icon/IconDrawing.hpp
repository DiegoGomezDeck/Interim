#ifndef IconDrawing_hpp
#define IconDrawing_hpp

#include "room/DrawnBox.hpp"
#include "splash/ColorCanvas.hpp"

#include <vector>


class IconDrawing {
private:
  std::vector<DrawnBox> _alto;

  void add(const std::vector<DrawnBox>& boxes);

  void addAlto();

  void addDesktopIn(const PageRect& screen);

  static ColorCanvas rowsOf(const std::vector<DrawnBox>& boxes, double scale, int pixels, int top, int height);

public:
  IconDrawing();

  ColorCanvas painted(int pixels) const;

  ColorCanvas rowsPainted(int pixels, int top, int height) const;

};


#endif
