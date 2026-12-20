#include "doctest.h"

#include "acceptance/InterimResources.hpp"
#include "disk/DiskRecord.hpp"
#include "files/TridentPackFile.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static std::string spruceServerPath() {
  return InterimResources::folder() + "/restricted/disks/trident/spruce-server.dsk300";
}

static const bool WITHOUT_SPRUCE_SERVER_PACK = !std::filesystem::is_regular_file(spruceServerPath());

TEST_CASE("TridentPackFile reads spruce-server.dsk300 as a T-300 pack, as ContrAlto 2 does: the header of its first sector names cylinder 0 and, in its left byte, head 0; the header at cylinder 2, head 3 names cylinder 2 and head 3" * doctest::skip(WITHOUT_SPRUCE_SERVER_PACK)) {
  const TridentPackFile pack(spruceServerPath());
  CHECK(pack.geometry().heads()                   == 19);
  CHECK(pack.read(0, 0, 0, DiskRecord::HEADER, 0) == 0);
  CHECK(pack.read(0, 0, 0, DiskRecord::HEADER, 1) == 010);
  CHECK(pack.read(2, 3, 4, DiskRecord::HEADER, 0) == 2);
  CHECK(pack.read(2, 3, 4, DiskRecord::HEADER, 1) == 01403);
}

TEST_CASE("TridentPackFile holds spruce-server.dsk300 in 44595576 bytes, not 289043010: the headers and labels of its 139365 sectors and the 20142 data records that are not all 0" * doctest::skip(WITHOUT_SPRUCE_SERVER_PACK)) {
  CHECK(TridentPackFile(spruceServerPath()).heldBytes() == 44595576);
}

TEST_SUITE_END();
