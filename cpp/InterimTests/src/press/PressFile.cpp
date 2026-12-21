#include "PressFile.hpp"


PressFile::PressFile(const std::vector<unsigned short>& words) :
  _words(words)
{
}

bool PressFile::isPress() const {
  return _words.size() >= RECORD_WORDS && directoryWord(PASSWD) == PASSWORD;
}

int PressFile::parts() const {
  return directoryWord(N_PARTS);
}

PressPart PressFile::part(int index) const {
  const int partDirectory = directoryWord(PD_START);
  const int entry         = index * PART_WORDS;
  return {(short) word(partDirectory, entry), word(partDirectory, entry + 1), word(partDirectory, entry + 2), word(partDirectory, entry + 3)};
}

std::vector<PressPart> PressFile::pages() const {
  std::vector<PressPart> pages;
  for (int index = 0; index < parts(); index++) {
    if (part(index).type == PressPart::PAGE) {
      pages.push_back(part(index));
    }
  }
  return pages;
}

std::vector<PressFont> PressFile::fonts() const {
  std::vector<PressFont> fonts;
  for (int index = 0; index < parts(); index++) {
    const PressPart directory = part(index);
    if (directory.type == PressPart::FONT_DIRECTORY) {
      for (int entry = 0; word(directory.start, entry) != 0; entry += word(directory.start, entry)) {
        fonts.push_back(fontAt(directory.start, entry));
      }
    }
  }
  return fonts;
}

unsigned short PressFile::word(int record, int word) const {
  return _words.at((size_t) (record * RECORD_WORDS + word));
}

int PressFile::documentDirectory() const {
  return (int) _words.size() / RECORD_WORDS - 1;
}

int PressFile::directoryWord(int word) const {
  return this->word(documentDirectory(), word);
}

int PressFile::byte(int record, int byte) const {
  const unsigned short value = word(record, byte / 2);
  return byte % 2 == 0 ? value >> 8 : value & 0377;
}

PressFont PressFile::fontAt(int record, int word) const {
  const int   first = word * 2;
  std::string family;
  for (int index = 0; index < byte(record, first + FAMILY); index++) {
    family += (char) byte(record, first + FAMILY + 1 + index);
  }
  const unsigned short setFont = this->word(record, word + SET_FONT);
  return {setFont >> 8, setFont & 0377, family, byte(record, first + FACE), (short) this->word(record, word + SIZE), this->word(record, word + ROTATION)};
}
