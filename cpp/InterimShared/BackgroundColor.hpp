#ifndef BackgroundColor_hpp
#define BackgroundColor_hpp

#include <string>


class BackgroundColor {
private:
  static const std::string HEXADECIMAL_DIGITS;
  static const char        MARK = '#';
  static const int         LENGTH;
  static const int         DIGITS;
  static const int         RADIX;
  static const int         RED;
  static const int         GREEN;
  static const int         BLUE;
  static const int         RED_WEIGHT;
  static const int         GREEN_WEIGHT;
  static const int         BLUE_WEIGHT;
  static const int         LIGHTEST;

  const std::string _text;

  static bool isHexadecimal(const std::string& digits);

  int componentAt(int position) const;

public:
  static const std::string BLACK;
  static const std::string GRAY;

  static bool isBackgroundColor(const std::string& text);

  static std::string complaintAbout(const std::string& said);

  explicit BackgroundColor(const std::string& text);

  int red() const;

  int green() const;

  int blue() const;

  bool isLight() const;

};


#endif
