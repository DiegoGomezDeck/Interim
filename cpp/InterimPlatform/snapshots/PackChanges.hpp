#ifndef PackChanges_hpp
#define PackChanges_hpp

#include "files/PackImage.hpp"
#include "snapshots/NamedBlocks.hpp"

#include <string>
#include <vector>


class PackChanges {
private:
  NamedBlocks _blocks;

  static std::vector<unsigned char> checksumOf(const PackImage& pack);

public:
  PackChanges(const PackImage& original, const PackImage& changed);

  explicit PackChanges(const std::vector<unsigned char>& bytes);

  bool areOf(const PackImage& pack) const;

  void applyTo(PackImage* original) const;

  std::vector<unsigned char> bytes() const;

};


#endif
