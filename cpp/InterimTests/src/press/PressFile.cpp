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

unsigned short PressFile::word(int record, int word) const {
  return _words.at((size_t) (record * RECORD_WORDS + word));
}

int PressFile::documentDirectory() const {
  return (int) _words.size() / RECORD_WORDS - 1;
}

int PressFile::directoryWord(int word) const {
  return this->word(documentDirectory(), word);
}
