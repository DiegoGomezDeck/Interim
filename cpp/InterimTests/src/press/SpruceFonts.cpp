#include "SpruceFonts.hpp"

#include <cstdlib>


SpruceFonts::SpruceFonts(const std::vector<unsigned short>& words) :
  _words(words),
  _families(),
  _segments()
{
  readIndex();
}

CharWidth SpruceFonts::charWidth(const PressFont& font, int character) const {
  const Segment* segment = segmentOf(font);
  if (segment == nullptr || character < segment->bc || character > segment->ec) {
    return {0, 0, 0, 0, NON_EXISTENT};
  }
  const size_t first = (size_t) (segment->sa + (character - segment->bc) * CHAR_WIDTH_WORDS);
  const double ws    = _words.at(first) + (double) _words.at(first + 1) / FRACTION_UNITS;
  return {ws, (short) _words.at(first + 4), (short) _words.at(first + 5), (short) _words.at(first + 6), (short) _words.at(first + 7)};
}

void SpruceFonts::readIndex() {
  for (size_t entry = 0; entry < _words.size() && _words[entry] != 0; entry += _words[entry] & 07777) {
    const int type = _words[entry] >> 12;
    if (type == NAME_ENTRY) {
      _families[nameAt((int) entry + 2)] = _words[entry + 1];
    } else if (type == CHARACTERS_ENTRY) {
      _segments.push_back({_words[entry + 1] >> 8, _words[entry + 1] & 0377, _words[entry + 2] >> 8, _words[entry + 2] & 0377, _words[entry + 3], _words[entry + 4], _words[entry + 5] << 16 | _words[entry + 6]});
    }
  }
}

std::string SpruceFonts::nameAt(int word) const {
  std::string name;
  const int   length = _words.at((size_t) word) >> 8;
  for (int byte = 1; byte <= length; byte++) {
    const unsigned short value = _words.at((size_t) (word + byte / 2));
    name += (char) (byte % 2 == 0 ? value >> 8 : value & 0377);
  }
  return name;
}

int SpruceFonts::sizeInMicas(const PressFont& font) {
  return font.size > 0 ? font.size * MICAS_PER_INCH / POINTS_PER_INCH : -font.size;
}

const SpruceFonts::Segment* SpruceFonts::segmentOf(const PressFont& font) const {
  const std::map<std::string, int>::const_iterator family = _families.find(font.family);
  if (family == _families.end()) {
    return nullptr;
  }
  const Segment* nearest = nullptr;
  for (const Segment& segment : _segments) {
    const bool matches = segment.family == family->second && segment.face == font.face && segment.rotation == font.rotation;
    if (matches && (nearest == nullptr || std::abs(segment.size - sizeInMicas(font)) < std::abs(nearest->size - sizeInMicas(font)))) {
      nearest = &segment;
    }
  }
  return nearest;
}
