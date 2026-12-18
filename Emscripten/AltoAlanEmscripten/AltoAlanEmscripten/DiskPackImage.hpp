#ifndef DiskPackImage_hpp
#define DiskPackImage_hpp

#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"

#include <vector>


class DiskPackImage {
private:
  static const int HEADS         = 2;
  static const int TRACK_SECTORS = 12;
  static const int SKIPPED_WORDS = 1;
  static const int HEADER_WORDS  = 2;
  static const int LABEL_WORDS   = 8;
  static const int DATA_WORDS    = 256;

  static void addWord(std::vector<unsigned char>& image, unsigned short word);

  static void addRecord(std::vector<unsigned char>& image, const DiskPack& pack, int cylinder, int head, int sector, DiskRecord record, int words);

  static void addSector(std::vector<unsigned char>& image, const DiskPack& pack, int cylinder, int head, int sector);

public:
  static std::vector<unsigned char> of(const DiskPack& pack);

};


#endif
