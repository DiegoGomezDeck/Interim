#include "CompressedSnapshot.hpp"

#include "files/Deflater.hpp"
#include "files/Inflater.hpp"


std::vector<unsigned char> CompressedSnapshot::bytesOf(const Snapshot& snapshot) {
  std::vector<unsigned char> bytes;
  for (int index = 0; index < snapshot.size(); index++) {
    bytes.push_back((unsigned char) (snapshot.word(index) >> BYTE_BITS));
    bytes.push_back((unsigned char) snapshot.word(index));
  }
  return Deflater::compressed(bytes);
}

std::unique_ptr<Snapshot> CompressedSnapshot::snapshotIn(const std::vector<unsigned char>& compressed) {
  const std::vector<unsigned char> bytes    = Inflater::inflated(compressed);
  std::unique_ptr<Snapshot>        snapshot = std::make_unique<Snapshot>();
  for (size_t high = 0; high + 1 < bytes.size(); high += 2) {
    snapshot->append((unsigned short) (bytes[high] << BYTE_BITS | bytes[high + 1]));
  }
  return snapshot;
}
