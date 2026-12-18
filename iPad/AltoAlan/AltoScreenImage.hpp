#ifndef AltoScreenImage_hpp
#define AltoScreenImage_hpp

#include "AltoScreen.hpp"
#include "ScreenRGBA.hpp"

#import <UIKit/UIKit.h>


class AltoScreenImage {
private:
  static const size_t BITS_PER_COMPONENT = 8;
  static const size_t BITS_PER_PIXEL     = 32;

  const size_t _width;
  const size_t _height;
  ScreenRGBA   _rgba;

public:
  explicit AltoScreenImage(const AltoScreen* screen);

  UIImage* paint();

};


#endif
