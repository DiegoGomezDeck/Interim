#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "dover/PrintedPage.hpp"
#include "fakes/AltoIIPROMFolderFake.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "files/InstalledPROMs.hpp"
#include "help/SnapshotNotes.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "session/PrintTray.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const std::string RESTRICTED     = "restricted";
static const int         SOME_SCANLINES = 100000;
static const std::string STATION_101 = "{\"drive0\": null, \"label\": \"One\", \"hostAddress\": \"101\"}";
static const std::string STATION_102 = "{\"drive0\": null, \"label\": \"Two\", \"hostAddress\": \"102\"}";
static const std::string STATION_103 = "{\"drive0\": null, \"label\": \"Three\", \"hostAddress\": \"103\"}";
static const std::string PLAIN       = "{\"drive0\": null, \"label\": \"Alone\"}";
static const std::string THREE_K     = "{\"drive0\": null, \"controlRAM\": \"3K\", \"label\": \"Alone\"}";
static const std::string THREE_K_101 = "{\"drive0\": null, \"controlRAM\": \"3K\", \"label\": \"One\", \"hostAddress\": \"101\"}";

static const InstalledPROMs NO_PROMS("nowhere", "nowhere");

static Room roomOf(const std::string& machines) {
  return RoomJSON::read("some.json", "{\"machines\": [" + machines + "]}");
}

static std::vector<std::unique_ptr<RunSession>> running(const Room& room, const PROMImages* proms, InterimSessionHost* host) {
  std::vector<std::unique_ptr<RunSession>> sessions;
  for (int machine = 0; machine < room.size(); machine++) {
    sessions.push_back(std::make_unique<RunSession>(room.machine(machine).run(), proms, RESTRICTED, host));
    sessions.back()->session()->machine()->run(1000 * (machine + 1));
  }
  return sessions;
}

static RoomSnapshot snapshotOf(const std::vector<std::unique_ptr<RunSession>>& sessions) {
  std::vector<MachineSnapshot> machines;
  for (const std::unique_ptr<RunSession>& session : sessions) {
    machines.push_back(session->snapshot());
  }
  return RoomSnapshot(machines);
}

static RoomSnapshot snapshotOf(const std::string& machines) {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  return snapshotOf(running(roomOf(machines), &proms, &host));
}

static RoomSnapshot opened(const std::vector<unsigned char>& bytes) {
  return RoomSnapshot::from(bytes);
}

static std::string refusal(const std::string& snapshot, const std::string& room) {
  return snapshotOf(snapshot).refusalFor(roomOf(room));
}

TEST_CASE("RoomSnapshot holds every Alto of a room in bytes, and gives them back in the room's order, each as it was") {
  const PROMImagesFake                           proms    = AltoIIPROMImagesFake::running();
  const Room                                     room     = roomOf(STATION_101 + ", " + STATION_102);
  std::ostringstream                             out;
  MillisClockFake                                clock;
  ConsoleSessionHost                             host(&clock, out);
  const std::vector<std::unique_ptr<RunSession>> saved    = running(room, &proms, &host);
  const RoomSnapshot                             snapshot = RoomSnapshot::from(snapshotOf(saved).bytes());
  REQUIRE(snapshot.machinesFor(room).size() == 2);
  for (int machine = 0; machine < room.size(); machine++) {
    RunSession opened(room.machine(machine).run(), &proms, snapshot.machinesFor(room)[(size_t) machine], &host);
    CHECK(opened.session()->cycles() == 1000 * (machine + 1));
    CHECK(SnapshotCopy::savesTheSame(*opened.session(), *saved[(size_t) machine]->session()));
  }
}

TEST_CASE("RoomSnapshot keeps which Altos of the room were off, and an Alto opened from it is as it was saved, whatever the room's file says of its power") {
  const std::string                              button = "{\"drive0\": null, \"label\": \"One\", \"hostAddress\": \"101\", \"power\": \"button\"}";
  const PROMImagesFake                           proms  = AltoIIPROMImagesFake::running();
  const Room                                     room   = roomOf(button + ", " + STATION_102);
  std::ostringstream                             out;
  MillisClockFake                                clock;
  ConsoleSessionHost                             host(&clock, out);
  const std::vector<std::unique_ptr<RunSession>> saved  = running(room, &proms, &host);
  saved[0]->session()->powerOn();
  saved[1]->session()->powerOff();
  const RoomSnapshot snapshot = RoomSnapshot::from(snapshotOf(saved).bytes());
  RunSession         first(room.machine(0).run(), &proms, snapshot.machinesFor(room)[0], &host);
  RunSession         second(room.machine(1).run(), &proms, snapshot.machinesFor(room)[1], &host);
  CHECK_FALSE(first.session()->isOff());
  CHECK(second.session()->isOff());
}

TEST_CASE("RoomSnapshot of the lanes of a room, each saved where it runs, has every Alto in the room's place, not in the order of the lanes") {
  const PROMImagesFake                           proms = AltoIIPROMImagesFake::running();
  const Room                                     room  = roomOf(STATION_101 + ", " + PLAIN + ", " + STATION_103);
  std::ostringstream                             out;
  MillisClockFake                                clock;
  ConsoleSessionHost                             host(&clock, out);
  const std::vector<std::unique_ptr<RunSession>> saved = running(room, &proms, &host);
  std::vector<RoomSnapshot>                      lanes;
  for (const RoomLane& lane : room.lanes()) {
    std::vector<MachineSnapshot> machines;
    for (int index = 0; index < lane.size(); index++) {
      machines.push_back(saved[(size_t) lane.machine(index)]->snapshot());
    }
    lanes.push_back(RoomSnapshot(machines));
  }
  REQUIRE(lanes.size() == 2);
  const std::vector<MachineSnapshot> joined = RoomSnapshot::ofLanes(room, lanes).machinesFor(room);
  for (int machine = 0; machine < room.size(); machine++) {
    CHECK(joined[(size_t) machine].bytes() == saved[(size_t) machine]->snapshot().bytes());
  }
}

TEST_CASE("RoomSnapshot starts with its signature and the checksum of the rest, which every later version has to read") {
  const std::vector<unsigned char> bytes = snapshotOf(PLAIN).bytes();
  CHECK(std::string(bytes.begin(), bytes.begin() + 16) == "Interim snapshot");
  CHECK(std::string(bytes.begin() + 24, bytes.begin() + 30) == "Alto 1");
}

TEST_CASE("RoomSnapshot is written to a file and read from it, and says which file it cannot read or write") {
  const TemporaryFolder folder;
  const RoomSnapshot    snapshot = snapshotOf(PLAIN);
  snapshot.writeTo(folder.file("one.snapshot"));
  CHECK(RoomSnapshot(folder.file("one.snapshot")).bytes() == snapshot.bytes());
  CHECK_THROWS_WITH_AS(RoomSnapshot("/nonexistent/one.snapshot"), "no snapshot file /nonexistent/one.snapshot", std::runtime_error);
  CHECK_THROWS_WITH_AS(snapshot.writeTo("/nonexistent/one.snapshot"), "cannot write the snapshot /nonexistent/one.snapshot", std::runtime_error);
}

TEST_CASE("RoomSnapshot refuses the bytes of something else, and bytes of its own that are damaged or cut short, before any Alto is built from them") {
  const std::vector<unsigned char> bytes   = snapshotOf(PLAIN).bytes();
  std::vector<unsigned char>       damaged = bytes;
  damaged[bytes.size() / 2] ^= 1;
  CHECK_THROWS_WITH_AS(opened(std::vector<unsigned char>()), "this is not a snapshot of Interim", std::runtime_error);
  CHECK_THROWS_WITH_AS(opened(std::vector<unsigned char>(1000, 7)), "this is not a snapshot of Interim", std::runtime_error);
  CHECK_THROWS_WITH_AS(opened(damaged), "the snapshot is damaged", std::runtime_error);
  for (const size_t length : { (size_t) 16, (size_t) 18, (size_t) 20, bytes.size() - 1 }) {
    CHECK_THROWS_WITH_AS(opened(std::vector<unsigned char>(bytes.begin(), bytes.begin() + (long) length)), "the snapshot is damaged", std::runtime_error);
  }
}

TEST_CASE("RoomSnapshot tells why a room cannot open it, naming the Alto by its host address and what differs, and gives such a room none of its Altos") {
  CHECK(refusal(STATION_101 + ", " + STATION_102, STATION_101 + ", " + STATION_102) == "");
  CHECK(refusal(STATION_101 + ", " + STATION_102, THREE_K_101 + ", " + STATION_102) == "the Alto 101 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM");
  CHECK(refusal(STATION_101 + ", " + STATION_102, STATION_101 + ", " + STATION_103) == "the Alto 102 of this snapshot has host address 102, and the room's has host address 103");
  CHECK_THROWS_WITH_AS(snapshotOf(PLAIN).machinesFor(roomOf(THREE_K)), "the Alto 42 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM", std::runtime_error);
}

TEST_CASE("RoomSnapshot names by its place in the room an Alto whose host address others have, as they may off the cable") {
  CHECK(refusal(PLAIN + ", " + PLAIN, PLAIN + ", " + THREE_K) == "the Alto number 2 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM");
}

TEST_CASE("RoomSnapshot is refused by a room of another number of Altos") {
  CHECK(refusal(PLAIN, STATION_101 + ", " + STATION_102) == "this snapshot has 1 Alto, and the room has 2 Altos");
}

static std::vector<unsigned short> wordsOf(const FrameBuffer& frame) {
  std::vector<unsigned short> words;
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      words.push_back(frame.word(scanline, word));
    }
  }
  return words;
}

TEST_CASE("RoomSnapshot gives the screen of every Alto as it was, in the room's order, with no room nor PROMs to run them") {
  const PROMImagesFake                     proms = AltoIIPROMImagesFake::running();
  std::ostringstream                       out;
  MillisClockFake                          clock;
  ConsoleSessionHost                       host(&clock, out);
  std::vector<std::unique_ptr<RunSession>> saved = running(roomOf(STATION_101 + ", " + STATION_102), &proms, &host);
  saved[1]->session()->machine()->run(SOME_SCANLINES);
  const RoomSnapshot                 snapshot = RoomSnapshot::from(snapshotOf(saved).bytes());
  const std::unique_ptr<FrameBuffer> first    = std::make_unique<FrameBuffer>();
  const std::unique_ptr<FrameBuffer> second   = std::make_unique<FrameBuffer>();
  REQUIRE(snapshot.size() == 2);
  snapshot.restoreScreen(0, first.get());
  snapshot.restoreScreen(1, second.get());
  CHECK(wordsOf(*first)  == wordsOf(saved[0]->session()->machine()->frameBuffer()));
  CHECK(wordsOf(*second) == wordsOf(saved[1]->session()->machine()->frameBuffer()));
  CHECK(wordsOf(*first)  != wordsOf(*second));
}

static const std::string PLAIN_ROOM = "{\"name\": \"Mine\", \"machines\": [" + PLAIN + "]}";

static std::string nameOpenedBy(const RoomSnapshot& snapshot) {
  return snapshot.roomOr(roomOf(STATION_101)).name();
}

TEST_CASE("RoomSnapshot carries the file of its room, and opens in that room and not in today's, whatever its hardware") {
  const RoomSnapshot saved  = snapshotOf(PLAIN).withRoomFile(RoomFile("rooms/mine.json", PLAIN_ROOM));
  const RoomSnapshot opened = RoomSnapshot::from(saved.bytes());
  const Room         room   = opened.roomOr(roomOf(THREE_K_101 + ", " + STATION_102));
  const RoomFile     file   = opened.roomFileOr(RoomFile("rooms/today.json", "{}"));
  CHECK(room.name() == "Mine");
  CHECK(opened.refusalFor(room) == "");
  CHECK(file.demo() == "rooms/mine.json");
  CHECK(file.json() == PLAIN_ROOM);
}

TEST_CASE("RoomSnapshot saved before it carried the file of its room opens in today's") {
  const RoomFile     today("rooms/today.json", PLAIN_ROOM);
  const RoomSnapshot opened = RoomSnapshot::from(snapshotOf(PLAIN).bytes());
  CHECK(nameOpenedBy(opened) == "some");
  CHECK(opened.roomFileOr(today).demo() == "rooms/today.json");
}

TEST_CASE("RoomSnapshot whose room says what this version cannot read opens in today's") {
  const RoomFile     today("rooms/today.json", PLAIN_ROOM);
  const RoomSnapshot opened = RoomSnapshot::from(snapshotOf(PLAIN).withRoomFile(RoomFile("rooms/mine.json", "{\"machines\": 7}")).bytes());
  CHECK(nameOpenedBy(opened) == "some");
  CHECK(opened.roomFileOr(today).demo() == "rooms/today.json");
}

TEST_CASE("RoomSnapshot of a run on the UDP cable opens at the host address it was saved with, which its user chose and its file does not say") {
  const std::string    json   = "{\"drive0\": null, \"ethernet\": \"udp\"}";
  const RoomFile       file("runs/cabled.json", json);
  const Room           saved(file.room().machine(0).run().onHostAddress(0123));
  const PROMImagesFake proms  = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  const RoomSnapshot   opened = RoomSnapshot::from(snapshotOf(running(saved, &proms, &host)).withRoomFile(file).bytes());
  const Room           room   = opened.roomOr(file.room());
  CHECK(room.machine(0).run().hostAddress() == 0123);
  CHECK(opened.refusalFor(room) == "");
}

TEST_CASE("RoomSnapshot carries the notes of who saved it, also without its PROMs and with other Altos in it, and one saved without them or before there were any has none") {
  const SnapshotNotes notes("The Gateway knows the net.\nType `SetTime` on 101.", "Ada");
  const RoomSnapshot  saved = snapshotOf(PLAIN).withNotes(notes);
  CHECK(RoomSnapshot::from(saved.bytes()).notes().text() == notes.text());
  CHECK(RoomSnapshot::from(saved.withoutPROMs().bytes()).notes().text() == notes.text());
  CHECK(RoomSnapshot::from(snapshotOf(PLAIN).withNotes(SnapshotNotes("", "")).bytes()).notes().isEmpty());
  CHECK(snapshotOf(PLAIN).withNotes(SnapshotNotes("", "")).bytes() == snapshotOf(PLAIN).bytes());
}

TEST_CASE("RoomSnapshot opened with no room at hand, as a file of the user, gives the file of the room it carries, or says why there is none to open") {
  const RoomSnapshot saved = snapshotOf(PLAIN);
  CHECK(saved.withRoomFile(RoomFile("rooms/mine.json", PLAIN_ROOM)).roomFile().json() == PLAIN_ROOM);
  CHECK_THROWS_WITH_AS(saved.roomFile(), "this snapshot does not carry its room: open the room it was saved in and choose it there", std::runtime_error);
  CHECK_THROWS_WITH_AS(saved.withRoomFile(RoomFile("rooms/mine.json", "{\"machines\": []}")).roomFile(), "the room mine.json has no machines: it is a list of machines, each a label and a run", std::invalid_argument);
}

TEST_CASE("RoomSnapshot takes from the file it is read from only the folder and the name of its room, as the file may come from anyone") {
  const RoomSnapshot opened = RoomSnapshot::from(snapshotOf(PLAIN).withRoomFile(RoomFile("../../../rooms/mine.json", PLAIN_ROOM)).bytes());
  CHECK(opened.roomFile().demo() == "rooms/mine.json");
}

TEST_CASE("RoomSnapshot has the PROMs of every Alto, so it opens where there are none, with the microcode it was saved with, and a snapshot of it has them too") {
  const PROMImagesFake none;
  const Room           room  = roomOf(STATION_101 + ", " + STATION_102);
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  const RoomSnapshot   saved = RoomSnapshot::from(snapshotOf(STATION_101 + ", " + STATION_102).bytes());
  RunSession           opened(room.machine(1).run(), &none, saved.machinesFor(room)[1], &host);
  opened.session()->machine()->run(SOME_SCANLINES);
  CHECK(saved.hasPROMs());
  CHECK(opened.session()->cycles() == 2000 + SOME_SCANLINES);
  CHECK(opened.snapshot().hasPROMs());
}

TEST_CASE("RoomSnapshot saved without the PROMs says so when they are not here either") {
  const RoomSnapshot    light = RoomSnapshot::from(snapshotOf(PLAIN).withoutPROMs().bytes());
  const Room            room  = roomOf(PLAIN);
  const TemporaryFolder folder;
  AltoIIPROMFolderFake::writeRunning(folder.path());
  CHECK_FALSE(light.hasPROMs());
  CHECK_NOTHROW(light.requirePROMs(room, InstalledPROMs("nowhere", folder.path())));
  CHECK_NOTHROW(snapshotOf(PLAIN).requirePROMs(room, NO_PROMS));
  CHECK_THROWS_WITH_AS(light.requirePROMs(room, NO_PROMS), "the ROMs of the Alto II XM are not here, and this snapshot does not carry them", std::runtime_error);
}

TEST_CASE("RoomSnapshot saved without the PROMs asks for each Alto those of its machine in the room, its own or Xerox's") {
  const std::string     own   = R"json({"label": "Own", "hostAddress": "102", "roms": "roms/sieve", "drive0": null})json";
  const Room            room  = roomOf(STATION_101 + ", " + own);
  const RoomSnapshot    light = snapshotOf(STATION_101 + ", " + own).withoutPROMs();
  const TemporaryFolder folder;
  AltoIIPROMFolderFake::writeRunning(folder.file("xerox"));
  CHECK_THROWS_AS(light.requirePROMs(room, InstalledPROMs(folder.path(), folder.file("xerox"))), std::runtime_error);
  AltoIIPROMFolderFake::writeRunningFlat(folder.file("roms/sieve"));
  CHECK_NOTHROW(light.requirePROMs(room, InstalledPROMs(folder.path(), folder.file("xerox"))));
  CHECK_THROWS_AS(light.requirePROMs(room, InstalledPROMs(folder.path(), "nowhere")), std::runtime_error);
}

static void printSheet(RunSession* session, unsigned short firstWord, int bitsPerInch) {
  const std::unique_ptr<PrintedPage> sheet = std::make_unique<PrintedPage>();
  sheet->setWord(0, 0, firstWord);
  sheet->setWord(PrintedPage::SCANLINES - 1, PrintedPage::SCANLINE_WORDS - 1, firstWord);
  sheet->setBitsPerInch(bitsPerInch);
  const_cast<PrintTray*>(&session->session()->printTray())->pagePrinted(*sheet);
}

TEST_CASE("RoomSnapshot has the sheets each Alto had printed, in the order they came out, and the Alto opened from it prints the next one after them") {
  const PROMImagesFake                           proms = AltoIIPROMImagesFake::running();
  const Room                                     room  = roomOf(STATION_101 + ", " + STATION_102);
  std::ostringstream                             out;
  MillisClockFake                                clock;
  ConsoleSessionHost                             host(&clock, out);
  const std::vector<std::unique_ptr<RunSession>> saved = running(room, &proms, &host);
  for (unsigned short sheet = 1; sheet <= 11; sheet++) {
    printSheet(saved[1].get(), sheet, 300 + sheet);
  }
  const RoomSnapshot snapshot = RoomSnapshot::from(snapshotOf(saved).bytes());
  RunSession         none(room.machine(0).run(), &proms, snapshot.machinesFor(room)[0], &host);
  RunSession         eleven(room.machine(1).run(), &proms, snapshot.machinesFor(room)[1], &host);
  const PrintTray&   tray     = eleven.session()->printTray();
  CHECK(none.session()->printTray().pages() == 0);
  REQUIRE(tray.pages() == 11);
  for (int page = 0; page < tray.pages(); page++) {
    CHECK(tray.page(page).word(0, 0) == page + 1);
    CHECK(tray.page(page).word(PrintedPage::SCANLINES - 1, PrintedPage::SCANLINE_WORDS - 1) == page + 1);
    CHECK(tray.page(page).bitsPerInch() == 301 + page);
  }
  printSheet(&eleven, 12, 384);
  CHECK(tray.page(11).word(0, 0) == 12);
}

TEST_CASE("RoomSnapshot keeps its printed sheets compressed: a blank one takes less than a hundredth of its bits") {
  const PROMImagesFake                           proms = AltoIIPROMImagesFake::running();
  std::ostringstream                             out;
  MillisClockFake                                clock;
  ConsoleSessionHost                             host(&clock, out);
  const std::vector<std::unique_ptr<RunSession>> saved   = running(roomOf(PLAIN), &proms, &host);
  const size_t                                   without = snapshotOf(saved).bytes().size();
  printSheet(saved[0].get(), 1, 384);
  CHECK(snapshotOf(saved).bytes().size() - without < PrintedPage::SCANLINES * PrintedPage::SCANLINE_WORDS * sizeof(unsigned short) / 100);
}
