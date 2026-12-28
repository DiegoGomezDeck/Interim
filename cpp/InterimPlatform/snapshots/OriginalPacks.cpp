#include "OriginalPacks.hpp"

#include "BlankTridentPack.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/TridentPackFiles.hpp"

#include <filesystem>
#include <stdexcept>


static const std::vector<DiskUnit> UNITS = { DiskUnit::DP0, DiskUnit::DP1 };

OriginalPacks::OriginalPacks(const std::string& restricted) :
  _restricted(restricted)
{
}

std::string OriginalPacks::fileOf(const Run& run, DiskUnit unit) {
  return unit == DiskUnit::DP0 ? run.drive0() : run.drive1();
}

std::string OriginalPacks::sourceOf(const Run& run, DiskUnit unit) const {
  return unit == DiskUnit::DP0 ? run.drive0In(_restricted) : run.drive1In(_restricted);
}

bool OriginalPacks::isHere(const std::string& source) {
  return BlankTridentPack::isNamed(source) || LocalResourceFiles().exists(source);
}

std::string OriginalPacks::nameOf(const std::string& source) {
  return std::filesystem::path(source).filename().string();
}

void OriginalPacks::requireHere(const std::string& source) {
  if (!isHere(source)) {
    throw std::runtime_error("the disk " + nameOf(source) + " is not here, and this snapshot does not carry it whole");
  }
}

void OriginalPacks::change(PackImage* original, const PackChanges& changes, const std::string& source) {
  if (!changes.areOf(*original)) {
    throw std::runtime_error("the disk " + nameOf(source) + " here is not the one this snapshot was saved with");
  }
  changes.applyTo(original);
}

void OriginalPacks::takeOutOf(MachineSnapshot* machine, const Run& run) const {
  for (const DiskUnit unit : UNITS) {
    if (!fileOf(run, unit).empty() && isHere(sourceOf(run, unit))) {
      machine->keepOnlyChangesOf(unit, DiskPackFile(sourceOf(run, unit)));
    }
  }
  const std::vector<std::string> tridents = run.tridentsIn(_restricted);
  for (size_t drive = 0; drive < tridents.size(); drive++) {
    if (!tridents[drive].empty() && isHere(tridents[drive])) {
      machine->keepOnlyChangesOfTrident((int) drive, *TridentPackFiles({ tridents[drive] }).pack(0));
    }
  }
}

void OriginalPacks::putBackIn(MachineSnapshot* machine, const Run& run) const {
  for (const DiskUnit unit : UNITS) {
    const std::unique_ptr<PackChanges> changes = machine->changesOf(unit);
    if (changes != nullptr) {
      requireHere(sourceOf(run, unit));
      DiskPackFile pack(sourceOf(run, unit));
      change(&pack, *changes, sourceOf(run, unit));
      machine->addPack(unit, pack);
    }
  }
  const std::vector<std::string> tridents = run.tridentsIn(_restricted);
  for (size_t drive = 0; drive < tridents.size(); drive++) {
    const std::unique_ptr<PackChanges> changes = machine->changesOfTrident((int) drive);
    if (changes != nullptr) {
      requireHere(tridents[drive]);
      const TridentPackFiles packs({ tridents[drive] });
      change(packs.pack(0), *changes, tridents[drive]);
      machine->addTridentPack((int) drive, *packs.pack(0));
    }
  }
}

std::vector<std::string> OriginalPacks::neededBy(const RoomSnapshot& snapshot, const Room& room) {
  const std::vector<MachineSnapshot>& machines = snapshot.machinesFor(room);
  std::vector<std::string>            needed;
  for (int machine = 0; machine < room.size(); machine++) {
    const Run&             run   = room.machine(machine).run();
    const MachineSnapshot& saved = machines[(size_t) machine];
    for (const DiskUnit unit : UNITS) {
      if (saved.changesOf(unit) != nullptr) {
        needed.push_back(fileOf(run, unit));
      }
    }
    for (size_t drive = 0; drive < run.tridents().size(); drive++) {
      if (saved.changesOfTrident((int) drive) != nullptr && !BlankTridentPack::isNamed(run.tridents()[drive])) {
        needed.push_back(run.tridents()[drive]);
      }
    }
  }
  return needed;
}

RoomSnapshot OriginalPacks::takenOutOf(const RoomSnapshot& snapshot, const Room& room) const {
  std::vector<MachineSnapshot> machines = snapshot.machinesFor(room);
  for (size_t machine = 0; machine < machines.size(); machine++) {
    takeOutOf(&machines[machine], room.machine((int) machine).run());
  }
  return snapshot.withMachines(machines);
}

RoomSnapshot OriginalPacks::putBackIn(const RoomSnapshot& snapshot, const Room& today) const {
  const Room                   room     = snapshot.roomOr(today);
  std::vector<MachineSnapshot> machines = snapshot.machinesFor(room);
  for (size_t machine = 0; machine < machines.size(); machine++) {
    putBackIn(&machines[machine], room.machine((int) machine).run());
  }
  return snapshot.withMachines(machines);
}
