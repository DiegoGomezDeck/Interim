#ifndef PackLabel_hpp
#define PackLabel_hpp

#include "panels/PageRect.hpp"

#include <string>


class PackLabel {
private:
  static constexpr double LARGEST           = 11;
  static constexpr double SMALLEST          = 8;
  static constexpr double WIDTH_OF_A_LETTER = 0.56;
  static constexpr double SIDES             = 8;
  static constexpr double EDGES             = 3;

  std::string _text;
  PageRect    _place;
  double      _letterSize;

  PackLabel(const std::string& text, const PageRect& place, double letterSize);

  static double widthOfTheLettersOf(const std::string& text);

public:
  static PackLabel none();

  static PackLabel on(const PageRect& glass, const std::string& pack);

  bool isShown() const;

  const std::string& text() const;

  const PageRect& place() const;

  double letterSize() const;

};


#endif
