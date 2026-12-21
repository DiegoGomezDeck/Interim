#ifndef SpruceFontsBuilder_hpp
#define SpruceFontsBuilder_hpp

#include <string>
#include <vector>


class SpruceFontsBuilder {
private:
  static const int NAME_ENTRY       = 1;
  static const int CHARACTERS_ENTRY = 3;
  static const int NAME_WORDS       = 12;
  static const int CHARACTERS_WORDS = 11;
  static const int CHAR_WIDTH_WORDS = 8;
  static const int RESOLUTION       = 3840;

  struct Segment {
    int                         family;
    int                         face;
    int                         bc;
    int                         size;
    int                         rotation;
    std::vector<unsigned short> widths;
  };

  std::vector<unsigned short> _index;
  std::vector<Segment>        _segments;

public:
  SpruceFontsBuilder() :
  _index(),
  _segments()
  {
  }

  void addName(int code, const std::string& name) {
    std::vector<unsigned short> entry(NAME_WORDS, 0);
    entry[0] = (unsigned short) (NAME_ENTRY << 12 | NAME_WORDS);
    entry[1] = (unsigned short) code;
    entry[2] = (unsigned short) (name.size() << 8 | (name.empty() ? 0 : (unsigned char) name[0]));
    for (size_t index = 1; index < name.size(); index++) {
      const size_t byte = index + 1;
      entry[2 + byte / 2] = (unsigned short) (entry[2 + byte / 2] | ((unsigned char) name[index] << (byte % 2 == 0 ? 8 : 0)));
    }
    _index.insert(_index.end(), entry.begin(), entry.end());
  }

  static std::vector<unsigned short> charWidth(int ws, int wsFraction, int os, int ob, int ds, int db) {
    return {(unsigned short) ws, (unsigned short) wsFraction, 0, 0, (unsigned short) os, (unsigned short) ob, (unsigned short) ds, (unsigned short) db};
  }

  void addSegment(int family, int face, int bc, int size, int rotation, const std::vector<std::vector<unsigned short> >& charWidths) {
    std::vector<unsigned short> widths;
    for (const std::vector<unsigned short>& charWidth : charWidths) {
      widths.insert(widths.end(), charWidth.begin(), charWidth.end());
    }
    _segments.push_back({family, face, bc, size, rotation, widths});
  }

  std::vector<unsigned short> words() const {
    std::vector<unsigned short> file  = _index;
    const size_t                index = file.size() + _segments.size() * CHARACTERS_WORDS + 1;
    size_t                      sa    = index;
    for (const Segment& segment : _segments) {
      const int ec = segment.bc + (int) segment.widths.size() / CHAR_WIDTH_WORDS - 1;
      file.push_back((unsigned short) (CHARACTERS_ENTRY << 12 | CHARACTERS_WORDS));
      file.push_back((unsigned short) (segment.family << 8 | segment.face));
      file.push_back((unsigned short) (segment.bc << 8 | ec));
      file.push_back((unsigned short) segment.size);
      file.push_back((unsigned short) segment.rotation);
      file.push_back((unsigned short) (sa >> 16));
      file.push_back((unsigned short) sa);
      file.push_back(0);
      file.push_back((unsigned short) segment.widths.size());
      file.push_back(RESOLUTION);
      file.push_back(RESOLUTION);
      sa += segment.widths.size();
    }
    file.push_back(0);
    for (const Segment& segment : _segments) {
      file.insert(file.end(), segment.widths.begin(), segment.widths.end());
    }
    return file;
  }

};


#endif
