#ifndef TridentPackFile_hpp
#define TridentPackFile_hpp

#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "files/ByteSource.hpp"
#include "files/Deflater.hpp"
#include "files/PackImage.hpp"
#include "trident/TridentDrive.hpp"

#include <stddef.h>
#include <string>
#include <vector>


class TridentPackFile : public PackImage {
private:
  static const int WORD_BYTES             = 2;
  static const int SKIPPED_BYTES          = 2;
  static const int HEADER_BYTES           = WORD_BYTES * TridentDrive::HEADER_WORDS;
  static const int LABEL_BYTES            = WORD_BYTES * TridentDrive::LABEL_WORDS;
  static const int HEADER_AND_LABEL_BYTES = HEADER_BYTES + LABEL_BYTES;
  static const int DATA_BYTES             = WORD_BYTES * TridentDrive::DATA_WORDS;
  static const int SECTOR_BYTES           = SKIPPED_BYTES + HEADER_AND_LABEL_BYTES + DATA_BYTES;

  PackGeometry                            _geometry;
  std::vector<unsigned char>              _headersAndLabels;
  std::vector<std::vector<unsigned char>> _data;

  static bool endsWith(const std::string& path, const std::string& extension);

  static int recordOffset(DiskRecord record);

  static bool isZero(const std::vector<unsigned char>& bytes, size_t first, size_t count);

  static unsigned short wordAt(const std::vector<unsigned char>& bytes, size_t low);

  static void storeWord(std::vector<unsigned char>* bytes, size_t low, unsigned short value);

  static size_t bytesLeftIn(ByteSource* image);

  void readImage(ByteSource* image, const std::string& name);

  size_t headerAndLabelOffset(int sector, DiskRecord record, int word) const;

public:
  explicit TridentPackFile(const std::string& path);

  explicit TridentPackFile(const PackGeometry& geometry);

  TridentPackFile(const PackGeometry& geometry, ByteSource* image, const std::string& name);

  static PackGeometry geometryOf(const std::string& path);

  static size_t imageBytes(const PackGeometry& geometry);

  PackGeometry geometry() const override;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override;

  std::vector<unsigned char> imageOf(int sector) const override;

  void replace(int sector, const std::vector<unsigned char>& image) override;

  std::vector<unsigned char> bytes() const;

  void addTo(Deflater* deflater) const;

  size_t heldBytes() const;

};


#endif
