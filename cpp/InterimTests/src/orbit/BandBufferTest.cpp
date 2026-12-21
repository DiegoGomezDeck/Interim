#include "doctest.h"

#include "orbit/BandBuffer.hpp"
#include "snapshot/SnapshotCopy.hpp"


TEST_CASE("BandBuffer restored from a snapshot holds the bits set in the one saved: bit 0 of word 0 of scan-line 0 and bit 4095 of scan-line 15 read 100000B and 1, every other word 0 (Orbit guide 1.1, 1.2)") {
  const int  scanLines     = 16;
  const int  scanLineWords = 256;
  BandBuffer saved;
  BandBuffer restored;
  saved.setBit(0, 0, true);
  saved.setBit(15, 4095, true);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(restored.readAndClear(0, 0) == 0100000);
  CHECK(restored.readAndClear(15, 255) == 1);
  int litWords = 0;
  for (int x = 0; x < scanLines; x++) {
    for (int word = 0; word < scanLineWords; word++) {
      if (restored.readAndClear(x, word) != 0) {
        litWords++;
      }
    }
  }
  CHECK(litWords == 0);
}
