#ifndef PressFile_hpp
#define PressFile_hpp

#include "press/PressPart.hpp"

#include <vector>


class PressFile {
private:
  static const int RECORD_WORDS = 256;
  static const int PASSWORD     = 27183;
  static const int PASSWD       = 0;
  static const int N_PARTS      = 2;
  static const int PD_START     = 3;
  static const int PART_WORDS   = 4;

  const std::vector<unsigned short> _words;

  int documentDirectory() const;

  int directoryWord(int word) const;

public:
  explicit PressFile(const std::vector<unsigned short>& words);

  bool isPress() const;

  int parts() const;

  PressPart part(int index) const;

  std::vector<PressPart> pages() const;

  unsigned short word(int record, int word) const;

};


#endif
