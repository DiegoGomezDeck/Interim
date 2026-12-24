#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "snapshot/SnapshotEntries.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <stdexcept>
#include <string>


static const int SAVED_CYCLES = 150000;
static const int LATER_CYCLES = 120000;

class SnapshotVersionsRig {
private:
  const PROMImagesFake       _proms;
  const AltoIIXMSystem       _system;
  const OneKRAMConfiguration _controlRAM;

public:
  Alto alto;

  explicit SnapshotVersionsRig(int hostAddress) :
    _proms(AltoIIPROMImagesFake::running()),
    _system(),
    _controlRAM(),
    alto(&_proms, &_system, &_controlRAM, hostAddress, AltoBoards::none())
  {
  }
};

static void addWaitingEvent(SnapshotEntries* scheduler, const std::string& name) {
  SnapshotEntries& events  = scheduler->at("events");
  SnapshotEntries& waiting = scheduler->at("waiting");
  SnapshotEntries  event   = SnapshotEntries::section();
  event.add("turn", waiting);
  event.add("time", scheduler->at("now"));
  events.add(name, event);
  waiting = SnapshotEntries::number((unsigned short) (waiting.number() + 1));
}

static bool saveTheSameButHostAddress(const Alto& first, const Alto& second) {
  SnapshotEntries firstEntries  = SnapshotEntries::savedBy(first);
  SnapshotEntries secondEntries = SnapshotEntries::savedBy(second);
  firstEntries.at("Ethernet").remove("hostAddress");
  secondEntries.at("Ethernet").remove("hostAddress");
  return firstEntries == secondEntries;
}

TEST_CASE("Alto opens a snapshot of another version of the emulator, as a snapshot only expires when the hardware changes: it ignores a section, a value and an event it does not know, keeps what it has for a value and an event the snapshot lacks, finds the rest in another order, and runs on as the one saved") {
  const int           savedHost    = 042;
  const int           restoredHost = 0123;
  SnapshotVersionsRig saved(savedHost);
  SnapshotVersionsRig restored(restoredHost);
  SnapshotEntries     colorDisplay = SnapshotEntries::section();
  SnapshotEntries     colorDrive   = SnapshotEntries::section();
  saved.alto.run(SAVED_CYCLES);
  SnapshotEntries version = SnapshotEntries::savedBy(saved.alto);
  colorDrive.add("sector", SnapshotEntries::number(5));
  colorDisplay.add("scanline", SnapshotEntries::number(7));
  colorDisplay.add("drive 0", colorDrive);
  version.add("color display", colorDisplay);
  version.at("disk").add("retries", SnapshotEntries::number(3));
  version.at("Ethernet").remove("hostAddress");
  version.at("scheduler").at("events").remove("Trident sector pulse");
  addWaitingEvent(&version.at("scheduler"), "color display word time");
  version.reverse();
  version.restore(&restored.alto);
  CHECK(restored.alto.cycles() == SAVED_CYCLES);
  CHECK(SnapshotEntries::savedBy(restored.alto).at("Ethernet").at("hostAddress").number() == restoredHost);
  CHECK(saveTheSameButHostAddress(restored.alto, saved.alto));
  saved.alto.run(LATER_CYCLES);
  restored.alto.run(LATER_CYCLES);
  CHECK_FALSE(restored.alto.isHalted());
  CHECK(restored.alto.cycles() == SAVED_CYCLES + LATER_CYCLES);
  CHECK(saveTheSameButHostAddress(restored.alto, saved.alto));
}

TEST_CASE("Alto keeps its power-on state when it opens a snapshot that lacks all of it") {
  SnapshotVersionsRig fresh(AltoHardware::DEFAULT_HOST_ADDRESS);
  SnapshotVersionsRig restored(AltoHardware::DEFAULT_HOST_ADDRESS);
  SnapshotEntries::section().restore(&restored.alto);
  CHECK(SnapshotEntries::savedBy(restored.alto) == SnapshotEntries::savedBy(fresh.alto));
}

TEST_CASE("Alto refuses a snapshot of an Alto with another control RAM, and says which memory differs") {
  SnapshotVersionsRig alto(AltoHardware::DEFAULT_HOST_ADDRESS);
  SnapshotEntries     version = SnapshotEntries::savedBy(alto.alto);
  version.at("processor").at("control RAM").at("words") = SnapshotEntries::number(0);
  CHECK_THROWS_WITH_AS(version.restore(&alto.alto), "the snapshot has 4 words of processor/control RAM/words, not 6144", std::logic_error);
}

TEST_CASE("Alto saves each name once in its section") {
  SnapshotVersionsRig alto(AltoHardware::DEFAULT_HOST_ADDRESS);
  CHECK(SnapshotEntries::savedBy(alto.alto).hasEveryNameOnce());
}

TEST_CASE("Alto restores every number and every block of words it saves, under the name it saved it") {
  SnapshotVersionsRig   alto(AltoHardware::DEFAULT_HOST_ADDRESS);
  SnapshotEntries       inverted    = SnapshotEntries::savedBy(alto.alto);
  const SnapshotEntries onlyBank    = inverted.at("processor").at("control RAM").at("bank");
  const SnapshotEntries scheduler   = inverted.at("scheduler");
  const SnapshotEntries transceiver = inverted.at("Ethernet").at("packet transceiver");
  const SnapshotEntries holdsPage   = inverted.at("Dover").at("holdsPage");
  const SnapshotEntries changes     = inverted.at("paced input").at("pacer").at("changes");
  const SnapshotEntries pastedText  = inverted.at("paced input").at("pasted text");
  const SnapshotEntries referencing = inverted.at("processor").at("memory interface").at("referencing");
  const SnapshotEntries memoryCycle = inverted.at("processor").at("memory interface").at("cycle");
  inverted.invertLastBits();
  inverted.at("processor").at("control RAM").at("bank")             = onlyBank;
  inverted.at("processor").at("memory interface").at("referencing") = referencing;
  inverted.at("processor").at("memory interface").at("cycle")       = memoryCycle;
  inverted.at("scheduler")                                          = scheduler;
  inverted.at("Ethernet").at("packet transceiver")                  = transceiver;
  inverted.at("Dover").at("holdsPage")                              = holdsPage;
  inverted.at("paced input").at("pacer").at("changes")              = changes;
  inverted.at("paced input").at("pasted text")                      = pastedText;
  inverted.restore(&alto.alto);
  CHECK(SnapshotEntries::savedBy(alto.alto) == inverted);
}
