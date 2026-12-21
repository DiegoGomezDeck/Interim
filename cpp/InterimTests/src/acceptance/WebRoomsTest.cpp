#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "files/RunFolderFiles.hpp"

#include <filesystem>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static std::filesystem::path webFolder() {
  return std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
}

TEST_CASE("The web's first room puts the Smalltalk-72 Music System on an Alto I and Smalltalk-76 on an Alto II XM side by side, each a run of the web's catalogue (rooms plan, decision D1)") {
  const RunFolderFiles runFolder((webFolder() / "runs").string());
  const RunCatalogue   catalogue(&runFolder);
  const RunFolderFiles roomFolder((webFolder() / "rooms").string());
  const Room           room = Room::of(RoomJSON::read("music-xmsmall.json", roomFolder.text("music-xmsmall.json")), &catalogue);
  REQUIRE(room.size() == 2);
  CHECK(room.machine(0).label() == "Alto I: Smalltalk-72 Music System");
  CHECK(room.machine(0).run().file() == "music.json");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(1).label() == "Alto II XM: Smalltalk-76");
  CHECK(room.machine(1).run().file() == "xmsmall.json");
  CHECK(room.machine(1).run().systemName() == "Alto II XM");
}

TEST_CASE("The web's Smalltalk room puts Smalltalk-72 on an Alto I, Smalltalk-76 on an Alto II XM and Smalltalk-80 on an Alto II XM with the 3K control RAM side by side, each a run of the web's catalogue (rooms plan, decision D1)") {
  const RunFolderFiles runFolder((webFolder() / "runs").string());
  const RunCatalogue   catalogue(&runFolder);
  const RunFolderFiles roomFolder((webFolder() / "rooms").string());
  const Room           room = Room::of(RoomJSON::read("smalltalks.json", roomFolder.text("smalltalks.json")), &catalogue);
  REQUIRE(room.size() == 3);
  CHECK(room.machine(0).label() == "Alto I: Smalltalk-72 Animation System");
  CHECK(room.machine(0).run().file() == "animation.json");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(1).label() == "Alto II XM: Smalltalk-76");
  CHECK(room.machine(1).run().file() == "xmsmall.json");
  CHECK(room.machine(1).run().systemName() == "Alto II XM");
  CHECK(room.machine(2).label() == "Alto II XM: Smalltalk-80");
  CHECK(room.machine(2).run().file() == "st80-maststlk.json");
  CHECK(room.machine(2).run().systemName() == "Alto II XM");
  CHECK(room.machine(2).run().controlRAM() == "3K");
}

TEST_CASE("Every web room is a room file whose machines are runs of the web's catalogue") {
  const RunFolderFiles           runFolder((webFolder() / "runs").string());
  const RunCatalogue             catalogue(&runFolder);
  const RunFolderFiles           roomFolder((webFolder() / "rooms").string());
  const std::vector<std::string> fileNames = roomFolder.fileNames();
  REQUIRE(fileNames.size() > 0);
  for (size_t index = 0; index < fileNames.size(); index++) {
    INFO(fileNames[index]);
    CHECK(Room::of(RoomJSON::read(fileNames[index], roomFolder.text(fileNames[index])), &catalogue).size() > 0);
  }
}

TEST_SUITE_END();
