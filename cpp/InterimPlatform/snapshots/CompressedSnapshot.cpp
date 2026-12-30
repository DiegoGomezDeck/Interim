#include "CompressedSnapshot.hpp"

#include "SharedConversions.hpp"
#include "files/Deflater.hpp"
#include "files/Inflater.hpp"
#include "words/Conversions.hpp"


CompressedSnapshot::CompressedSnapshot() :
  _snapshot(new Snapshot())
{
}

CompressedSnapshot::CompressedSnapshot(const std::vector<unsigned char>& compressed) :
  CompressedSnapshot()
{
  const std::vector<unsigned char> bytes = Inflater::inflated(compressed);
  for (size_t high = 0; high + 1 < bytes.size(); high += 2) {
    _snapshot->append(Conversions::toUnsignedShort(bytes[high] << BYTE_BITS | bytes[high + 1]));
  }
}

CompressedSnapshot::~CompressedSnapshot() {
  delete _snapshot;
}

Snapshot* CompressedSnapshot::snapshot() const {
  return _snapshot;
}

std::vector<unsigned char> CompressedSnapshot::bytes() const {
  std::vector<unsigned char> bytes;
  for (int index = 0; index < _snapshot->size(); index++) {
    bytes.push_back(SharedConversions::toByte(_snapshot->word(index) >> BYTE_BITS));
    bytes.push_back(SharedConversions::toByte(_snapshot->word(index)));
  }
  return Deflater::compressed(bytes);
}
