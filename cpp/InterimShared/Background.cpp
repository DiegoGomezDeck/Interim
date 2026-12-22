#include "Background.hpp"

#include "BackgroundColor.hpp"


Background Background::none() {
  return Background(BackgroundColor::BLACK);
}

Background::Background(const std::string& color) :
  _color(color)
{
}

Background::Background(const Background& other) :
  _color(other._color)
{
}

const std::string& Background::color() const {
  return _color;
}

bool Background::hasColor() const {
  return _color != BackgroundColor::BLACK;
}
