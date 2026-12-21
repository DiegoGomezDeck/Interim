#ifndef PressFileBuilder_hpp
#define PressFileBuilder_hpp

#include <string>
#include <vector>


class PressFileBuilder {
private:
  static const int RECORD_WORDS = 256;
  static const int PASSWORD     = 27183;
  static const int PART_WORDS   = 4;
  static const int FONT_WORDS   = 16;
  static const int FAMILY_BYTES = 20;

  std::vector<unsigned short> _words;
  std::vector<unsigned short> _partDirectory;

  void putByte(std::vector<unsigned short>& words, int byte, int value) {
    const size_t word = (size_t) (byte / 2);
    if (byte % 2 == 0) {
      words[word] = (unsigned short) ((words[word] & 0377) | (value << 8));
    } else {
      words[word] = (unsigned short) ((words[word] & 0177400) | (value & 0377));
    }
  }

  int records() const {
    return (int) _words.size() / RECORD_WORDS;
  }

  void addPart(int type, int start, int padding) {
    _partDirectory.push_back((unsigned short) type);
    _partDirectory.push_back((unsigned short) start);
    _partDirectory.push_back((unsigned short) (records() - start));
    _partDirectory.push_back((unsigned short) padding);
  }

  void addRecords(const std::vector<unsigned short>& words) {
    const size_t padded = (words.size() + RECORD_WORDS - 1) / RECORD_WORDS * RECORD_WORDS;
    _words.insert(_words.end(), words.begin(), words.end());
    _words.insert(_words.end(), padded - words.size(), 0);
  }

public:
  PressFileBuilder() :
  _words(),
  _partDirectory()
  {
  }

  static std::vector<unsigned short> bytes(const std::string& text) {
    std::vector<unsigned short> words((text.size() + 1) / 2, 0);
    for (size_t index = 0; index < text.size(); index++) {
      const int shift = index % 2 == 0 ? 8 : 0;
      words[index / 2] = (unsigned short) (words[index / 2] | ((unsigned char) text[index] << shift));
    }
    return words;
  }

  void addPage(const std::string& dataList, const std::vector<unsigned short>& entityList) {
    const int                   start = records();
    std::vector<unsigned short> words = bytes(dataList);
    words.push_back(0);
    words.insert(words.end(), entityList.begin(), entityList.end());
    addRecords(words);
    addPart(0, start, records() * RECORD_WORDS - start * RECORD_WORDS - (int) words.size());
  }

  void addFontDirectory(const std::vector<std::vector<unsigned short> >& entries) {
    const int                   start = records();
    std::vector<unsigned short> words;
    for (const std::vector<unsigned short>& entry : entries) {
      words.insert(words.end(), entry.begin(), entry.end());
    }
    words.push_back(0);
    addRecords(words);
    addPart(1, start, 0);
  }

  static std::vector<unsigned short> font(int set, int font, const std::string& family, int face, int size, int rotation) {
    std::vector<unsigned short> entry(FONT_WORDS, 0);
    PressFileBuilder            builder;
    entry[0] = FONT_WORDS;
    entry[1] = (unsigned short) (set << 8 | font);
    entry[2] = 0177;
    builder.putByte(entry, 6, (int) family.size());
    for (size_t index = 0; index < family.size() && index < FAMILY_BYTES - 1; index++) {
      builder.putByte(entry, 7 + (int) index, (unsigned char) family[index]);
    }
    builder.putByte(entry, 26, face);
    entry[14] = (unsigned short) size;
    entry[15] = (unsigned short) rotation;
    return entry;
  }

  static std::vector<unsigned short> entity(const std::vector<int>& commands, int fontSet, int dataStart, int dataLength, int xe, int ye) {
    std::vector<unsigned short> words((commands.size() + 1) / 2, 0);
    PressFileBuilder            builder;
    for (size_t index = 0; index < commands.size(); index++) {
      builder.putByte(words, (int) index, commands[index]);
    }
    if (commands.size() % 2 == 1) {
      builder.putByte(words, (int) commands.size(), 0377);
    }
    words.push_back((unsigned short) fontSet);
    words.push_back((unsigned short) (dataStart >> 16));
    words.push_back((unsigned short) dataStart);
    words.push_back((unsigned short) (dataLength >> 16));
    words.push_back((unsigned short) dataLength);
    words.push_back((unsigned short) xe);
    words.push_back((unsigned short) ye);
    words.insert(words.end(), 4, 0);
    words.push_back((unsigned short) (words.size() + 1));
    return words;
  }

  std::vector<unsigned short> words() const {
    std::vector<unsigned short> file          = _words;
    const int                   partDirectory = records();
    std::vector<unsigned short> directory     = _partDirectory;
    directory.resize((directory.size() + RECORD_WORDS - 1) / RECORD_WORDS * RECORD_WORDS, 0);
    file.insert(file.end(), directory.begin(), directory.end());
    std::vector<unsigned short> documentDirectory(RECORD_WORDS, 0);
    documentDirectory[0] = PASSWORD;
    documentDirectory[1] = (unsigned short) (file.size() / RECORD_WORDS + 1);
    documentDirectory[2] = (unsigned short) (_partDirectory.size() / PART_WORDS);
    documentDirectory[3] = (unsigned short) partDirectory;
    documentDirectory[4] = (unsigned short) (directory.size() / RECORD_WORDS);
    file.insert(file.end(), documentDirectory.begin(), documentDirectory.end());
    return file;
  }

};


#endif
