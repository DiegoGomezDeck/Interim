#ifndef DiskPackFile_hpp
#define DiskPackFile_hpp

#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "files/PackImage.hpp"

#include <string>
#include <vector>


class DiskPackFile : public PackImage {
private:
  std::vector<unsigned char> _bytes;

  static std::vector<unsigned char> bytesOf(const std::string& path);

  static void requireWholeCylinders(const std::string& path, size_t bytes);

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
