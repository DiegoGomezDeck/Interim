#ifndef SpruceFonts_hpp
#define SpruceFonts_hpp

#include "press/CharWidth.hpp"
#include "press/PressFont.hpp"

#include <map>
#include <string>
#include <vector>


class SpruceFonts {
private:
  static const int NAME_ENTRY       = 1;
  static const int CHARACTERS_ENTRY = 3;
  static const int CHAR_WIDTH_WORDS = 8;
  static const int MICAS_PER_INCH   = 2540;
  static const int POINTS_PER_INCH  = 72;
  static const int NON_EXISTENT     = -1;
  static const int FRACTION_UNITS   = 0200000;

  struct Segment {
    int family;
    int face;
    int bc;
    int ec;
    int size;
    int rotation;
    int sa;
  };

  const std::vector<unsigned short> _words;
  std::map<std::string, int>        _families;
  std::vector<Segment>              _segments;

  void readIndex();

  std::string nameAt(int word) const;

  static int sizeInMicas(const PressFont& font);

  const Segment* segmentOf(const PressFont& font) const;

public:
  explicit SpruceFonts(const std::vector<unsigned short>& words);

  CharWidth charWidth(const PressFont& font, int character) const;

};


#endif
