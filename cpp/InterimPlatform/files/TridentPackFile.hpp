#ifndef TridentPackFile_hpp
#define TridentPackFile_hpp

#include "disk/DiskRecord.hpp"
#include "trident/TridentGeometry.hpp"
#include "trident/TridentPack.hpp"

#include <stddef.h>
#include <string>
#include <vector>


class TridentPackFile : public TridentPack {
private:
  static const int WORD_BYTES    = 2;
  static const int SKIPPED_BYTES = 2;
  static const int HEADER_BYTES  = WORD_BYTES * TridentGeometry::HEADER_WORDS;
  static const int LABEL_BYTES   = WORD_BYTES * TridentGeometry::LABEL_WORDS;
  static const int DATA_BYTES    = WORD_BYTES * TridentGeometry::DATA_WORDS;
  static const int SECTOR_BYTES  = SKIPPED_BYTES + HEADER_BYTES + LABEL_BYTES + DATA_BYTES;

  TridentGeometry            _geometry;
  std::vector<unsigned char> _bytes;

  static TridentGeometry geometryOf(const std::string& path);

  static bool endsWith(const std::string& path, const std::string& extension);

  static std::vector<unsigned char> bytesOf(const std::string& path, const TridentGeometry& geometry);

  static int recordOffset(DiskRecord record);

  size_t offset(int cylinder, int head, int sector, DiskRecord record, int word) const;

public:
  explicit TridentPackFile(const std::string& path);

  explicit TridentPackFile(const TridentGeometry& geometry);

  static size_t imageBytes(const TridentGeometry& geometry);

  TridentGeometry geometry() const override;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override;

  const std::vector<unsigned char>& bytes() const;

};


#endif
