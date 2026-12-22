#ifndef Background_hpp
#define Background_hpp

#include <string>


class Background {
private:
  const std::string _color;

public:
  static Background none();

  explicit Background(const std::string& color);

  explicit Background(const Background& other);

  const std::string& color() const;

  bool hasColor() const;

};


#endif
