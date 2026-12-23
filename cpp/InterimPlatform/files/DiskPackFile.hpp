#ifndef DiskPackFile_hpp
#define DiskPackFile_hpp

#include "disk/DiabloDrive.hpp"
#include "disk/DiskAddress.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "files/PackImage.hpp"

#include <string>
#include <vector>


class DiskPackFile : public PackImage {
private:
  static const int WORD_BYTES     = 2;
  static const int SKIPPED_BYTES  = 2;
  static const int HEADER_BYTES   = WORD_BYTES * DiabloDrive::HEADER_WORDS;
  static const int LABEL_BYTES    = WORD_BYTES * DiabloDrive::LABEL_WORDS;
  static const int DATA_BYTES     = WORD_BYTES * DiabloDrive::DATA_WORDS;
  static const int SECTOR_BYTES   = SKIPPED_BYTES + HEADER_BYTES + LABEL_BYTES + DATA_BYTES;
  static const int CYLINDER_BYTES = DiskAddress::CYLINDER_PAGES * SECTOR_BYTES;

  std::vector<unsigned char> _bytes;

  static std::vector<unsigned char> bytesOf(const std::string& path);

  static void requireWholeCylinders(const std::string& path, size_t bytes);

  static int recordOffset(DiskRecord record);

  static size_t offset(int cylinder, int head, int sector, DiskRecord record, int word);

public:
  explicit DiskPackFile(const std::string& path);

  explicit DiskPackFile(const std::vector<unsigned char>& image);

  PackGeometry geometry() const override;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override;

  std::vector<unsigned char> imageOf(int sector) const override;

  void replace(int sector, const std::vector<unsigned char>& image) override;

  const std::vector<unsigned char>& bytes() const;

};


#endif
