#ifndef TridentPackFile_hpp
#define TridentPackFile_hpp

#include "disk/DiskRecord.hpp"
#include "trident/TridentDrive.hpp"
#include "trident/TridentGeometry.hpp"
#include "trident/TridentPack.hpp"

#include <stddef.h>
#include <string>
#include <vector>
#include <zlib.h>


class TridentPackFile : public TridentPack {
private:
  static const int WORD_BYTES             = 2;
  static const int SKIPPED_BYTES          = 2;
  static const int HEADER_BYTES           = WORD_BYTES * TridentDrive::HEADER_WORDS;
  static const int LABEL_BYTES            = WORD_BYTES * TridentDrive::LABEL_WORDS;
  static const int HEADER_AND_LABEL_BYTES = HEADER_BYTES + LABEL_BYTES;
  static const int DATA_BYTES             = WORD_BYTES * TridentDrive::DATA_WORDS;
  static const int SECTOR_BYTES           = SKIPPED_BYTES + HEADER_AND_LABEL_BYTES + DATA_BYTES;
  static const int READ_BUFFER_BYTES      = 1 << 20;

  TridentGeometry                         _geometry;
  std::vector<unsigned char>              _headersAndLabels;
  std::vector<std::vector<unsigned char>> _data;

  static TridentGeometry geometryOf(const std::string& path);

  static bool endsWith(const std::string& path, const std::string& extension);

  static int recordOffset(DiskRecord record);

  static bool isZero(const std::vector<unsigned char>& bytes, size_t first, size_t count);

  static unsigned short wordAt(const std::vector<unsigned char>& bytes, size_t low);

  static void storeWord(std::vector<unsigned char>* bytes, size_t low, unsigned short value);

  static size_t bytesLeftIn(gzFile image);

  void readImage(const std::string& path);

  void readSector(int sector, const std::vector<unsigned char>& bytes);

  size_t headerAndLabelOffset(int sector, DiskRecord record, int word) const;

public:
  explicit TridentPackFile(const std::string& path);

  explicit TridentPackFile(const TridentGeometry& geometry);

  static size_t imageBytes(const TridentGeometry& geometry);

  TridentGeometry geometry() const override;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override;

  std::vector<unsigned char> bytes() const;

  size_t heldBytes() const;

};


#endif
