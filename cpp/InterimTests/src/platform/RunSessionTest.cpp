#include "doctest.h"

#include "Run.hpp"
#include "RunJSON.hpp"
#include "audio/Loudspeaker.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "fakes/UTILOUTMicrocodeFake.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshots/MachineHardware.hpp"
#include "snapshots/MachineSnapshot.hpp"
#include "trident/TridentFunctions.hpp"

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const std::string RESTRICTED         = "restricted";
static const int         ONE_CYLINDER_BYTES = 2 * 12 * 534;

TEST_CASE("RunSession runs the run's Alto on the run's Ethernet host address, which RSNF reads onto BUS[8-15] (manual 3.4, 7.1)") {
  const unsigned int   busNoneRSNFLoadL = MicroWords::bs(BusSource::NONE) | MicroWords::f1(EmulatorFunctions::RSNF) | MicroWords::LOAD_L;
  const unsigned short bus              = 0177523;
  const int            cycles           = 10;
  const PROMImagesFake proms            = AltoIIPROMImagesFake::repeating(busNoneRSNFLoadL);
  const Run            run              = RunJSON::read("addressed.json", "{\"drive0\": null, \"hostAddress\": \"123\"}");
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           running(run, &proms, RESTRICTED, &host);
  running.session()->machine()->run(cycles);
  CHECK(running.session()->machine()->processor().registers().l() == bus);
}

TEST_CASE("RunSession of a run with a Trident drive runs an Alto with the Trident board and the drive's pack: the emulator's STARTF with AC0 40B wakes task 3, whose STATUS shows drive 0 on line and ready") {
  const unsigned int                      lFromStatusAt3    = MicroWords::bs(BusSource::NONE) | MicroWords::f2(TridentFunctions::STATUS) | MicroWords::LOAD_L | MicroWords::next(3);
  const unsigned short                    notOnLineNotReady = 0006000;
  const unsigned short                    runEnableOn       = 040;
  const int                               startfFromR5      = 5;
  const int                               startCycles       = 12;
  const TridentMicroInstructionMemoryFake microcode(lFromStatusAt3);
  const PROMImagesFake                    proms = AltoIIPROMImagesFake::holding(microcode);
  const Run                               run   = RunJSON::read("trident.json", "{\"drive0\": null, \"trident0\": \"blank T-80\"}");
  std::ostringstream                      out;
  MillisClockFake                         clock;
  ConsoleSessionHost                      host(&clock, out);
  RunSession                              running(run, &proms, RESTRICTED, &host);
  running.session()->machine()->loadableRegisters().loadR(startfFromR5, runEnableOn);
  running.session()->machine()->run(startCycles);
  CHECK(running.session()->machine()->processor().currentTask()                        == Task::TRIDENT_OUTPUT);
  CHECK((running.session()->machine()->processor().registers().l() & notOnLineNotReady) == 0);
}

TEST_CASE("RunSession of a run without Trident drives runs an Alto without the Trident board") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Run            run   = RunJSON::read("diablo.json", "{\"drive0\": null}");
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           running(run, &proms, RESTRICTED, &host);
  CHECK(running.session()->machine()->lacksBoardOf(Task::TRIDENT_OUTPUT));
}

static std::vector<unsigned short> heardFromUTILOUT(const std::string& json) {
  const unsigned short utilout9 = 0000100;
  const PROMImagesFake proms    = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const Run            run      = RunJSON::read("pinball.json", json);
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  AudioSinkSpy         sink;
  RunSession           running(run, &proms, RESTRICTED, &host);
  running.session()->connectAudioSink(&sink);
  UTILOUTMicrocodeFake::storeAtUTILOUT(running.session()->machine(), utilout9);
  return sink.samples();
}

TEST_CASE("RunSession plugs a loudspeaker into the utility port of the Alto of a run that says so, and nothing into another's") {
  CHECK(heardFromUTILOUT("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}") == std::vector<unsigned short>({Loudspeaker::PUSHED}));
  CHECK(heardFromUTILOUT("{\"drive0\": null}").empty());
}

static std::vector<unsigned short> heardFromAudioDAC(const std::string& json) {
  const int            audioDAC = 0177776;
  const PROMImagesFake proms    = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  AudioSinkSpy         sink;
  RunSession           running(RunJSON::read("music.json", json), &proms, RESTRICTED, &host);
  running.session()->connectAudioSink(&sink);
  const_cast<MainMemory&>(running.session()->machine()->mainMemory()).write(audioDAC, 0123, Task::EMULATOR, false);
  return sink.samples();
}

TEST_CASE("RunSession plugs an audio DAC into the Alto of a run that plays through it, and none into another's") {
  CHECK(heardFromAudioDAC("{\"drive0\": null, \"playsAudioDAC\": true}") == std::vector<unsigned short>({ 0123 }));
  CHECK(heardFromAudioDAC("{\"drive0\": null}").empty());
  CHECK(heardFromAudioDAC("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}").empty());
}

static int sheetsFedFromUTILOUT(const std::string& json) {
  const unsigned short feed1023 = 0101777;
  const PROMImagesFake proms    = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           running(RunJSON::read("gypsy.json", json), &proms, RESTRICTED, &host);
  UTILOUTMicrocodeFake::storeAtUTILOUT(running.session()->machine(), feed1023);
  running.session()->deliverPrintedPages();
  return running.session()->printTray().pages();
}

TEST_CASE("RunSession plugs a HyType printer into the utility port of the Alto of a run that says so, and its sheets fall into the session's print tray") {
  CHECK(sheetsFedFromUTILOUT("{\"drive0\": null, \"utilityPort\": \"hytype\"}") == 2);
  CHECK(sheetsFedFromUTILOUT("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}") == 0);
}

static bool hasOrbitBoard(const std::string& json) {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           running(RunJSON::read("printed.json", json), &proms, RESTRICTED, &host);
  return !running.session()->machine()->lacksBoardOf(Task::ORBIT);
}

TEST_CASE("RunSession of a run that prints on the Dover runs an Alto with the Orbit board") {
  CHECK(hasOrbitBoard("{\"drive0\": null, \"printer\": \"dover\"}"));
}

TEST_CASE("RunSession of a run that does not print runs an Alto without the Orbit board") {
  CHECK_FALSE(hasOrbitBoard("{\"drive0\": null}"));
}

static bool startsOff(const std::string& json) {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           running(RunJSON::read("powered.json", json), &proms, RESTRICTED, &host);
  return running.session()->isOff();
}

TEST_CASE("RunSession of a run whose Alto waits for its power button starts with it off, and with it on otherwise") {
  CHECK(startsOff("{\"drive0\": null, \"power\": \"button\"}"));
  CHECK_FALSE(startsOff("{\"drive0\": null, \"power\": \"auto\"}"));
  CHECK_FALSE(startsOff("{\"drive0\": null, \"power\": \"auto+button\"}"));
  CHECK_FALSE(startsOff("{\"drive0\": null}"));
}

TEST_CASE("RunSession reads the packs of the run's drives from the restricted resources, and says which it cannot read") {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Run            run   = RunJSON::read("missing.json", "{\"drive0\": \"disks/missing.dsk\"}");
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  CHECK_THROWS_WITH_AS(RunSession(run, &proms, RESTRICTED, &host), "no disk pack image file restricted/disks/missing.dsk", std::runtime_error);
}

TEST_CASE("RunSession gives the pack in each Diablo drive of its run, and none for an empty drive") {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-RunSession";
  const PROMImagesFake        proms  = AltoIIPROMImagesFake::running();
  std::ostringstream          out;
  MillisClockFake             clock;
  ConsoleSessionHost          host(&clock, out);
  std::filesystem::create_directories(folder);
  std::ofstream(folder / "one-cylinder.dsk") << std::string(ONE_CYLINDER_BYTES, '\x11');
  const RunSession running(RunJSON::read("second.json", "{\"drive0\": null, \"drive1\": \"one-cylinder.dsk\"}"), &proms, folder.string(), &host);
  CHECK((running.pack(DiskUnit::DP0) == NULL));
  CHECK(running.pack(DiskUnit::DP1)->bytes() == std::vector<unsigned char>(ONE_CYLINDER_BYTES, 0x11));
}

class ChangedPackRig {
private:
  const PROMImagesFake _proms;
  std::ostringstream   _out;
  MillisClockFake      _clock;
  ConsoleSessionHost   _host;

public:
  const TemporaryFolder folder;
  const Run             run;
  RunSession            running;

  ChangedPackRig() :
    _proms(AltoIIPROMImagesFake::running()),
    _out(),
    _clock(),
    _host(&_clock, _out),
    folder(),
    run(RunJSON::read("changed.json", "{\"drive0\": \"first.dsk\"}")),
    running(run, &_proms, withItsPacks(folder), &_host)
  {
  }

  static std::string withItsPacks(const TemporaryFolder& folder) {
    folder.write("first.dsk", std::string(ONE_CYLINDER_BYTES, '\x11'));
    folder.write("second.dsk", std::string(ONE_CYLINDER_BYTES, '\x22'));
    folder.write("broken.dsk", std::string(3, '\x33'));
    return folder.path();
  }

  void change(DiskUnit unit, const std::string& pack) {
    running.changePack(unit, folder.file(pack));
  }

  int firstByteIn(DiskUnit unit) const {
    return running.pack(unit)->bytes()[0];
  }
};

TEST_CASE("RunSession changes the pack of a drive while its Alto runs: the Alto goes on from its cycle, and its snapshot carries the new pack") {
  const int      cycles = 150000;
  ChangedPackRig rig;
  rig.running.session()->machine()->run(cycles);
  rig.change(DiskUnit::DP0, "second.dsk");
  CHECK(rig.running.session()->cycles() == cycles);
  CHECK(rig.firstByteIn(DiskUnit::DP0) == 0x22);
  rig.running.session()->machine()->run(cycles);
  CHECK(rig.running.session()->cycles() == 2 * cycles);
  const std::unique_ptr<DiskPackFile> saved(rig.running.snapshot().createPack(DiskUnit::DP0));
  CHECK(saved->bytes()[0] == 0x22);
}

TEST_CASE("RunSession puts a pack in a drive that was empty") {
  ChangedPackRig rig;
  rig.change(DiskUnit::DP1, "second.dsk");
  CHECK(rig.firstByteIn(DiskUnit::DP0) == 0x11);
  CHECK(rig.firstByteIn(DiskUnit::DP1) == 0x22);
}

TEST_CASE("RunSession powers its Alto on with the pack that was changed") {
  ChangedPackRig rig;
  rig.change(DiskUnit::DP0, "second.dsk");
  rig.running.session()->powerOff();
  rig.running.session()->powerOn();
  CHECK(rig.running.session()->cycles() == 0);
  CHECK(rig.firstByteIn(DiskUnit::DP0) == 0x22);
}

TEST_CASE("RunSession tells in its snapshots the packs that its drives hold now, so that a room without them says so before it opens one") {
  ChangedPackRig        rig;
  const MachineHardware room(rig.run);
  CHECK(rig.running.snapshot().hardware().differenceFrom(room) == "");
  rig.change(DiskUnit::DP0, "second.dsk");
  CHECK(rig.running.snapshot().hardware().differenceFrom(room) == "");
  rig.change(DiskUnit::DP1, "second.dsk");
  CHECK(rig.running.snapshot().hardware().differenceFrom(room) == "has a Diablo 31 pack in drive 1, and the room's has no pack in drive 1");
}

TEST_CASE("RunSession leaves its pack in the drive when the new one is not a pack, and says why") {
  ChangedPackRig rig;
  CHECK_THROWS_AS(rig.change(DiskUnit::DP0, "broken.dsk"), std::runtime_error);
  CHECK(rig.firstByteIn(DiskUnit::DP0) == 0x11);
}

TEST_CASE("RunSession opened from the snapshot of another, by its bytes, runs on as the one saved, with the packs as they were at that moment and no need of the files they were read from: Diablo and Trident") {
  const int                   savedCycles = 150000;
  const int                   laterCycles = 120000;
  const std::filesystem::path folder      = std::filesystem::temp_directory_path() / "InterimTests-RunSessionSnapshot";
  const PROMImagesFake        proms       = AltoIIPROMImagesFake::running();
  const Run                   run         = RunJSON::read("saved.json", "{\"drive0\": null, \"drive1\": \"one-cylinder.dsk\", \"trident3\": \"blank T-80\", \"printer\": \"dover\"}");
  std::ostringstream          out;
  MillisClockFake             clock;
  ConsoleSessionHost          host(&clock, out);
  std::filesystem::create_directories(folder);
  std::ofstream(folder / "one-cylinder.dsk") << std::string(ONE_CYLINDER_BYTES, '\x11');
  RunSession saved(run, &proms, folder.string(), &host);
  std::filesystem::remove_all(folder);
  saved.session()->machine()->run(savedCycles);
  const_cast<DiskPackFile*>(saved.pack(DiskUnit::DP1))->write(0, 1, 11, DiskRecord::DATA, 255, 0x9ABC);
  const_cast<TridentPackFile*>(saved.tridentPack(3))->write(814, 4, 8, DiskRecord::DATA, 1023, 0x5678);
  RunSession restored(run, &proms, MachineSnapshot(saved.snapshot().bytes()), &host);
  CHECK(restored.session()->cycles() == savedCycles);
  CHECK(SnapshotCopy::savesTheSame(*saved.session(), *restored.session()));
  CHECK((restored.pack(DiskUnit::DP0) == NULL));
  CHECK(restored.pack(DiskUnit::DP1)->read(0, 1, 11, DiskRecord::DATA, 255) == 0x9ABC);
  CHECK((restored.pack(DiskUnit::DP1)->bytes() == saved.pack(DiskUnit::DP1)->bytes()));
  CHECK((restored.tridentPack(0) == NULL));
  CHECK(restored.tridentPack(3)->read(814, 4, 8, DiskRecord::DATA, 1023) == 0x5678);
  CHECK(restored.tridentPack(3)->heldBytes() == saved.tridentPack(3)->heldBytes());
  saved.session()->machine()->run(laterCycles);
  restored.session()->machine()->run(laterCycles);
  CHECK(SnapshotCopy::savesTheSame(*saved.session(), *restored.session()));
}
