#include "OriginalPacks.hpp"

#include "BlankTridentPack.hpp"
#include "SharedConversions.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/TridentPackFiles.hpp"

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
  return source.substr(source.rfind("/") + 1);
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
  for (int drive = 0; drive < SharedConversions::toInt(tridents.size()); drive++) {
    if (!tridents[SharedConversions::toIndex(drive)].empty() && isHere(tridents[SharedConversions::toIndex(drive)])) {
      machine->keepOnlyChangesOfTrident(drive, *TridentPackFiles({ tridents[SharedConversions::toIndex(drive)] }).pack(0));
    }
  }
}

void OriginalPacks::putBackIn(MachineSnapshot* machine, const Run& run) const {
  for (const DiskUnit unit : UNITS) {
    if (machine->hasChangesOf(unit)) {
      requireHere(sourceOf(run, unit));
      DiskPackFile pack(sourceOf(run, unit));
      change(&pack, machine->changesOf(unit), sourceOf(run, unit));
      machine->addPack(unit, pack);
    }
  }
  const std::vector<std::string> tridents = run.tridentsIn(_restricted);
  for (int drive = 0; drive < SharedConversions::toInt(tridents.size()); drive++) {
    if (machine->hasChangesOfTrident(drive)) {
      requireHere(tridents[SharedConversions::toIndex(drive)]);
      const TridentPackFiles packs({ tridents[SharedConversions::toIndex(drive)] });
      change(packs.pack(0), machine->changesOfTrident(drive), tridents[SharedConversions::toIndex(drive)]);
      machine->addTridentPack(drive, *packs.pack(0));
    }
  }
}

std::vector<std::string> OriginalPacks::neededBy(const RoomSnapshot& snapshot, const Room& room) {
  const std::vector<MachineSnapshot>& machines = snapshot.machinesFor(room);
  std::vector<std::string>            needed;
  for (int machine = 0; machine < room.size(); machine++) {
    const Run&             run   = room.machine(machine).run();
    const MachineSnapshot& saved = machines[SharedConversions::toIndex(machine)];
    for (const DiskUnit unit : UNITS) {
      if (saved.hasChangesOf(unit)) {
        needed.push_back(fileOf(run, unit));
      }
    }
    for (int drive = 0; drive < SharedConversions::toInt(run.tridents().size()); drive++) {
      if (saved.hasChangesOfTrident(drive) && !BlankTridentPack::isNamed(run.tridents()[SharedConversions::toIndex(drive)])) {
        needed.push_back(run.tridents()[SharedConversions::toIndex(drive)]);
      }
    }
  }
  return needed;
}

RoomSnapshot OriginalPacks::takenOutOf(const RoomSnapshot& snapshot, const Room& room) const {
  std::vector<MachineSnapshot> machines;
  for (const MachineSnapshot& saved : snapshot.machinesFor(room)) {
    MachineSnapshot machine(saved);
    takeOutOf(&machine, room.machine(SharedConversions::toInt(machines.size())).run());
    machines.push_back(machine);
  }
  return snapshot.withMachines(machines);
}

RoomSnapshot OriginalPacks::putBackIn(const RoomSnapshot& snapshot, const Room& today) const {
  const Room                   room = snapshot.roomOr(today);
  std::vector<MachineSnapshot> machines;
  for (const MachineSnapshot& saved : snapshot.machinesFor(room)) {
    MachineSnapshot machine(saved);
    putBackIn(&machine, room.machine(SharedConversions::toInt(machines.size())).run());
    machines.push_back(machine);
  }
  return snapshot.withMachines(machines);
}
