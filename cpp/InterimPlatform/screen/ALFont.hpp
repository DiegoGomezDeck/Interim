#ifndef ALFont_hpp
#define ALFont_hpp

#include "screen/TextImage.hpp"

#include <cstddef>
#include <string>
#include <vector>


class ALFont {
private:
  static const int            HEIGHT_WORD     = 0;
  static const int            FONTBASE        = 2;
  static const unsigned short LAST_BLOCK      = 1;
  static const int            EXTENSION_WIDTH = 16;
  static const int            HD_SHIFT        = 8;
  static const unsigned short XH_MASK         = 0377;
  static const size_t         ADDRESS_MASK    = 0177777;

  std::vector<unsigned short> _words;

  size_t xwOf(int code) const;

  void appendCharacter(TextImage& image, int code) const;

public:
  explicit ALFont(const std::vector<unsigned short>& words);

  int height() const;

  TextImage imageOf(const std::string& text) const;

};


#endif
