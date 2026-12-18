#include "DiskPackImage.hpp"


std::vector<unsigned char> DiskPackImage::of(const DiskPack& pack) {
  std::vector<unsigned char> image;
  for (int cylinder = 0; cylinder < pack.cylinders(); cylinder++) {
    for (int head = 0; head < HEADS; head++) {
      for (int sector = 0; sector < TRACK_SECTORS; sector++) {
        addSector(image, pack, cylinder, head, sector);
      }
    }
  }
  return image;
}

void DiskPackImage::addSector(std::vector<unsigned char>& image, const DiskPack& pack, int cylinder, int head, int sector) {
  for (int skipped = 0; skipped < SKIPPED_WORDS; skipped++) {
    addWord(image, 0);
  }
  addRecord(image, pack, cylinder, head, sector, DiskRecord::HEADER, HEADER_WORDS);
  addRecord(image, pack, cylinder, head, sector, DiskRecord::LABEL, LABEL_WORDS);
  addRecord(image, pack, cylinder, head, sector, DiskRecord::DATA, DATA_WORDS);
}

void DiskPackImage::addRecord(std::vector<unsigned char>& image, const DiskPack& pack, int cylinder, int head, int sector, DiskRecord record, int words) {
  for (int word = 0; word < words; word++) {
    addWord(image, pack.read(cylinder, head, sector, record, word));
  }
}

void DiskPackImage::addWord(std::vector<unsigned char>& image, unsigned short word) {
  image.push_back((unsigned char) (word & 0xFF));
  image.push_back((unsigned char) (word >> 8));
}
