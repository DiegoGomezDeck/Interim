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

  const std::string _text;

  int componentAt(int position) const;

public:
  static const std::string BLACK;

  static bool isBackgroundColor(const std::string& text);

  static std::string complaintAbout(const std::string& said);

  explicit BackgroundColor(const std::string& text);

  int red() const;

  int green() const;

  int blue() const;

};


#endif
