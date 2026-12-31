#ifndef SplashDrawing_hpp
#define SplashDrawing_hpp

#include "images/PNGPicture.hpp"
#include "room/DrawnBox.hpp"
#include "splash/ColorCanvas.hpp"

#include <vector>


class SplashDrawing {
private:
  PNGPicture            _motto;
  std::vector<DrawnBox> _boxes;

  void addAlto();

  void addDesktopIn(const PageRect& screen);

  void add(const std::vector<DrawnBox>& boxes);

public:
  static const int WIDTH  = 768;
  static const int HEIGHT = 1024;

  explicit SplashDrawing(const PNGPicture& motto);

  ColorCanvas painted(int scale) const;

  ColorCanvas rowsPainted(int scale, int top, int height) const;

};


#endif
