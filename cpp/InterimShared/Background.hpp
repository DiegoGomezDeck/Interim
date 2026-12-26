#ifndef Background_hpp
#define Background_hpp

#include <string>


class Background {
private:
  const std::string _color;
  const std::string _image;
  const std::string _fit;
  const std::string _credit;

  const std::string& colorWhenNoneIsSaid() const;

public:
  static const std::string FILL;
  static const std::string FIT;
  static const std::string TILE;
  static const std::string NO_COLOR;

  static Background none();

  explicit Background(const std::string& color);

  Background(const std::string& color, const std::string& image, const std::string& fit, const std::string& credit);

  explicit Background(const Background& other);

  const std::string& color() const;

  bool hasColor() const;

  const std::string& image() const;

  bool hasImage() const;

  const std::string& fit() const;

  const std::string& credit() const;

};


#endif
