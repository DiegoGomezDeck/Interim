#ifndef DiskPackFile_hpp
#define DiskPackFile_hpp

#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"

#include <string>
#include <vector>


class DiskPackFile : public DiskPack {
private:
  static const int HEADS         = 2;
  static const int TRACK_SECTORS = 12;
  static const int SECTOR_BYTES  = 534;
  static const int SKIPPED_BYTES = 2;
  static const int HEADER_BYTES  = 4;
  static const int LABEL_BYTES   = 16;

  std::vector<unsigned char> _bytes;

  static std::vector<unsigned char> bytesOf(const std::string& path);

  static int recordOffset(DiskRecord record);

  static size_t offset(int cylinder, int head, int sector, DiskRecord record, int word);

public:
  explicit DiskPackFile(const std::string& path);

  int cylinders() const override;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override;

  const std::vector<unsigned char>& bytes() const;

};


#endif
