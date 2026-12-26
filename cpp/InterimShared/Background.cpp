#include "Background.hpp"

#include "BackgroundColor.hpp"


const std::string Background::FILL     = "fill";
const std::string Background::FIT      = "fit";
const std::string Background::TILE     = "tile";
const std::string Background::NO_COLOR = "";

Background Background::none() {
  return Background(NO_COLOR);
}

Background::Background(const std::string& color) :
  _color(color),
  _image(""),
  _fit(FILL),
  _credit("")
{
}

Background::Background(const std::string& color, const std::string& image, const std::string& fit, const std::string& credit) :
  _color(color),
  _image(image),
  _fit(fit),
  _credit(credit)
{
}

Background::Background(const Background& other) :
  _color(other._color),
  _image(other._image),
  _fit(other._fit),
  _credit(other._credit)
{
}

const std::string& Background::color() const {
  return hasColor() ? _color : colorWhenNoneIsSaid();
}

bool Background::hasColor() const {
  return !_color.empty();
}

const std::string& Background::image() const {
  return _image;
}

bool Background::hasImage() const {
  return !_image.empty();
}

const std::string& Background::fit() const {
  return _fit;
}

const std::string& Background::credit() const {
  return _credit;
}

const std::string& Background::colorWhenNoneIsSaid() const {
  return hasImage() ? BackgroundColor::BLACK : BackgroundColor::GRAY;
}
