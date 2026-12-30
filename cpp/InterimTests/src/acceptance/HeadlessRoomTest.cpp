#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "files/PackFileWords.hpp"
#include "files/DiskPackFile.hpp"
#include "files/TridentPackFile.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/HeadlessRoom.hpp"
#include "running/OperatorScript.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static RoomFile tridentRoom() {
  return RoomFile("trident.json", "{\"machines\": [{\"label\": \"IFS\", \"hostAddress\": \"3\", \"controlRAM\": \"1K\", \"drive0\": \"disks/diablo/good/IFS.dsk\", \"trident0\": \"blank T-300\"}]}");
}

TEST_CASE("A HeadlessRoom runs the Altos of a room with no screen as an operator script says: TFU, typed at the Executive of IFS.dsk, starts to certify the blank T-300, and the pack saved in a file has what it wrote" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("IFS.dsk"))) {
  const std::string saved = (std::filesystem::temp_directory_path() / "InterimTests-HeadlessRoom.dsk300").string();
  std::ostringstream out;
  HeadlessRoom      room(tridentRoom(), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  OperatorScript("run 60000000\ntype 0 tfu certify 1\\r\nrun 60000000\ntype 0 ok\nrun 60000000\nsave 0 " + saved + "\n").performOn(&room);
  const TridentPackFile pack(saved);
  std::filesystem::remove(saved);
  CHECK(pack.heldBytes() > TridentPackFile(PackGeometry::T300).heldBytes());
}

static const std::string DIAG = "{\"label\": \"Alone\", \"controlRAM\": \"1K\", \"drive0\": \"contralto2/Disks/diag.dsk\"}";

static std::string textOf(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

static RoomFile roomOf(const std::string& machines) {
  return RoomFile("diag.json", "{\"machines\": [" + machines + "]}");
}

TEST_CASE("A HeadlessRoom saves in a file the pack of drive 0 of an Alto with no Trident, with the file that a command copied" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  const std::string  saved = (std::filesystem::temp_directory_path() / "InterimTests-HeadlessRoom.dsk").string();
  std::ostringstream out;
  HeadlessRoom       room(roomOf(DIAG), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  OperatorScript("run 60000000\ntype 0 Copy Saved.Al _ SysFont.Al\\r\nrun 80000000\nsave 0 " + saved + "\n").performOn(&room);
  const DiskPackFile pack(saved);
  std::filesystem::remove(saved);
  CHECK(PackFileWords::bytesOf(pack, "SysFont.Al").size() == 2442);
  CHECK(PackFileWords::bytesOf(pack, "Saved.Al") == PackFileWords::bytesOf(pack, "SysFont.Al"));
}

TEST_CASE("A HeadlessRoom saves a snapshot of its room in a file as an operator script says, with a command still being typed, and another opened from the file runs on as it does" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  const RoomFile    room      = roomOf(DIAG);
  const std::string resources = InterimResources::folder() + "/restricted";
  const std::string saved     = (std::filesystem::temp_directory_path() / "InterimTests-HeadlessRoom.snapshot").string();
  std::ostringstream out;
  HeadlessRoom       running(room, InterimResources::folder(), resources, out);
  OperatorScript("run 60000000\ntype 0 ?\nsnapshot " + saved + "\n").performOn(&running);
  HeadlessRoom opened(room, RoomSnapshot(saved), InterimResources::folder(), resources, out);
  std::filesystem::remove(saved);
  CHECK((opened.snapshot().bytes() == running.snapshot().bytes()));
  const OperatorScript onwards("run 5000000\ntype 0 dmt\\r\nrun 10000000\n");
  onwards.performOn(&running);
  onwards.performOn(&opened);
  CHECK((opened.snapshot().bytes() == running.snapshot().bytes()));
}

TEST_CASE("A HeadlessRoom saves the file of its room in the snapshot, and one opened from it is in that room, whatever today's file says" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  const std::string  resources = InterimResources::folder() + "/restricted";
  const RoomFile     today("diag.json", "{\"name\": \"Today\", \"machines\": [{\"label\": \"Alone\", \"controlRAM\": \"3K\", \"drive0\": null}]}");
  std::ostringstream out;
  HeadlessRoom       running(roomOf(DIAG), InterimResources::folder(), resources, out);
  HeadlessRoom       opened(today, running.snapshot(), InterimResources::folder(), resources, out);
  CHECK(opened.snapshot().roomFileOr(today).json() == roomOf(DIAG).json());
}

TEST_CASE("A HeadlessRoom opened from a snapshot without its disks nor its PROMs takes them from the folder of the others" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  const std::string  resources = InterimResources::folder() + "/restricted";
  const RoomFile     room      = roomOf(DIAG);
  std::ostringstream out;
  HeadlessRoom       running(room, InterimResources::folder(), resources, out);
  running.runFor(60000000);
  const RoomSnapshot whole = running.snapshot();
  const RoomSnapshot light = OriginalPacks(resources).takenOutOf(whole, room.room()).withoutPROMs();
  HeadlessRoom       opened(room, light, InterimResources::folder(), resources, out);
  CHECK(light.bytes().size() < whole.bytes().size() / 2);
  CHECK_FALSE(light.hasPROMs());
  CHECK((opened.snapshot().bytes() == whole.bytes()));
}

TEST_CASE("A HeadlessRoom keeps apart the Altos off the room's cable, which may share a host address: each runs as it does alone in a room, and hears nothing of the others" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  const int          booted    = 60000000;
  const std::string  resources = InterimResources::folder() + "/restricted";
  const RoomFile     roomOfOne = roomOf(DIAG);
  const RoomFile     roomOfTwo = roomOf(DIAG + ", " + DIAG);
  std::ostringstream out;
  HeadlessRoom       one(roomOfOne, InterimResources::folder(), resources, out);
  HeadlessRoom       two(roomOfTwo, InterimResources::folder(), resources, out);
  one.runFor(booted);
  two.runFor(booted);
  const RoomSnapshot alone = one.snapshot();
  const RoomSnapshot both  = two.snapshot();
  CHECK((both.machinesFor(roomOfTwo.room())[0].bytes() == alone.machinesFor(roomOfOne.room())[0].bytes()));
  CHECK((both.machinesFor(roomOfTwo.room())[1].bytes() == alone.machinesFor(roomOfOne.room())[0].bytes()));
}

TEST_CASE("A HeadlessRoom saves the picture of the screen of an Alto in a file as an operator script says: the Executive of diag.dsk is not the black screen it starts with" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  const TemporaryFolder folder;
  std::ostringstream    out;
  HeadlessRoom          room(roomOf(DIAG), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  OperatorScript("picture 0 " + folder.file("start.png") + "\nrun 60000000\npicture 0 " + folder.file("executive.png") + "\n").performOn(&room);
  const std::string start = textOf(folder.file("start.png"));
  CHECK(start.substr(1, 3) == "PNG");
  CHECK(textOf(folder.file("executive.png")).size() == start.size());
  CHECK(textOf(folder.file("executive.png")) != start);
}

TEST_CASE("A HeadlessRoom tells whether the screen of an Alto shows a text, in the letters of the SysFont.Al of its own pack: the Executive's line does, once diag.dsk has booted" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  std::ostringstream out;
  HeadlessRoom       room(roomOf(DIAG), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  CHECK_FALSE(room.shows(0, "Alto Executive/"));
  OperatorScript("await 0 100000000 Alto Executive/\n").performOn(&room);
  CHECK(room.shows(0, "Alto Executive/"));
  CHECK_FALSE(room.shows(0, "Smalltalk"));
}

TEST_CASE("A HeadlessRoom waits, as an operator script says, until a program typed at the Executive has ended: Asm, on bcpl.dsk, has said by then how many code words DMTMain.asm has" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("bcpl.dsk"))) {
  std::ostringstream out;
  HeadlessRoom       room(roomOf("{\"label\": \"Alone\", \"controlRAM\": \"1K\", \"drive0\": \"contralto2/Disks/bcpl.dsk\"}"), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  OperatorScript("await 0 100000000 Alto Executive/\ntype 0 Asm DMTMain.asm\\r\nawait 0 900000000 Alto Executive/\n").performOn(&room);
  CHECK(room.shows(0, "3255 CODE WORDS"));
}

TEST_CASE("A HeadlessRoom tells when an Alto is in Swat, by the title of its screen, white on black: diag.dsk is there once the Executive has run Swat, a file that is no program" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk"))) {
  std::ostringstream out;
  HeadlessRoom       room(roomOf(DIAG), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  OperatorScript("await 0 100000000 Alto Executive/\ntype 0 Swat\\r\nawait 0 40000000 Type\n").performOn(&room);
  CHECK_FALSE(room.isInSwat(0));
  OperatorScript("type 0 x\nrun 40000000\n").performOn(&room);
  CHECK(room.isInSwat(0));
}

TEST_CASE("A HeadlessRoom cannot tell the text on the screen of an Alto whose pack has no SysFont.Al, as animation.dsk, and says so" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("animation.dsk"))) {
  std::ostringstream out;
  HeadlessRoom       room(roomOf("{\"label\": \"Alone\", \"controlRAM\": \"1K\", \"drive0\": \"contralto2/Disks/animation.dsk\"}"), InterimResources::folder(), InterimResources::folder() + "/restricted", out);
  CHECK_THROWS_WITH_AS(room.shows(0, "Alto"), "no SysFont.Al in the pack of drive 0, to read the screen with", std::runtime_error);
}

TEST_SUITE_END();
