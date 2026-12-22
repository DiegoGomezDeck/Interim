#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "files/RunFolderFiles.hpp"
#include "files/TridentPackFile.hpp"
#include "running/HeadlessRoom.hpp"
#include "running/OperatorScript.hpp"

#include <filesystem>
#include <sstream>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static Room tridentRoom() {
  const std::filesystem::path webFolder = std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
  const RunFolderFiles        runFolder((webFolder / "runs").string());
  const RunCatalogue          catalogue(&runFolder);
  return Room::of(RoomJSON::read("trident.json", "{\"machines\": [{\"run\": \"trident-blank\", \"label\": \"IFS\", \"hostAddress\": \"3\"}]}"), &catalogue);
}

TEST_CASE("A HeadlessRoom runs the Altos of a room with no screen as an operator script says: TFU, typed at the Executive of IFS.dsk, starts to certify the blank T-300, and the pack saved in a file has what it wrote" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("IFS.dsk"))) {
  const std::string saved = (std::filesystem::temp_directory_path() / "InterimTests-HeadlessRoom.dsk300").string();
  std::ostringstream out;
  HeadlessRoom      room(tridentRoom(), InterimResources::folder() + "/restricted", out);
  OperatorScript("run 60000000\ntype 0 tfu certify 1\\r\nrun 60000000\ntype 0 ok\nrun 60000000\nsave 0 " + saved + "\n").performOn(&room);
  const TridentPackFile pack(saved);
  std::filesystem::remove(saved);
  CHECK(pack.heldBytes() > TridentPackFile(PackGeometry::T300).heldBytes());
}

TEST_SUITE_END();
