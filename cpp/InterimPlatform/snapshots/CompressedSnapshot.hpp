#ifndef CompressedSnapshot_hpp
#define CompressedSnapshot_hpp

#include "snapshot/Snapshot.hpp"

#include <vector>


class CompressedSnapshot {
private:
  static const int BYTE_BITS = 8;

  Snapshot* const _snapshot;

public:
  CompressedSnapshot();

  explicit CompressedSnapshot(const std::vector<unsigned char>& compressed);

  ~CompressedSnapshot();

  CompressedSnapshot(const CompressedSnapshot&) = delete;

  CompressedSnapshot& operator=(const CompressedSnapshot&) = delete;

  Snapshot* snapshot() const;

  std::vector<unsigned char> bytes() const;

};


#endif
