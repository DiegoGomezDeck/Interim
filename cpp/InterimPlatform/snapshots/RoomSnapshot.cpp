#include "RoomSnapshot.hpp"

#include "HostAddress.hpp"
#include "SharedConversions.hpp"
#include "files/Bytes.hpp"
#include "hashing/CRC32.hpp"
#include "snapshots/SnapshotBytes.hpp"
#include "words/Conversions.hpp"

#include <map>
#include <stdexcept>


static const std::string SIGNATURE      = "Interim snapshot";
static const std::string ROOM_DEMO      = "room file";
static const std::string ROOM_JSON      = "room JSON";
static const std::string DESCRIPTION    = "description";
static const std::string AUTHOR         = "author";
static const size_t      CHECKSUM_BYTES = 4;
static const int         BYTE_BITS      = 8;

RoomSnapshot::RoomSnapshot(const std::vector<MachineSnapshot>& machines, const std::optional<RoomFile>& roomFile, const SnapshotNotes& notes) :
  _machines(machines),
  _roomFile(roomFile),
  _notes(notes)
{
}

RoomSnapshot::RoomSnapshot(const RoomSnapshot& that) :
  _machines(that._machines),
  _roomFile(that._roomFile),
  _notes(that._notes)
{
}

RoomSnapshot::RoomSnapshot(const std::vector<MachineSnapshot>& machines) :
  _machines(machines),
  _roomFile(),
  _notes()
{
}

RoomSnapshot::RoomSnapshot(const NamedBlocks& blocks) :
  _machines(machinesIn(blocks)),
  _roomFile(roomFileIn(blocks)),
  _notes(notesIn(blocks))
{
}

RoomSnapshot::RoomSnapshot(const std::string& path) :
  RoomSnapshot(NamedBlocks(blocksIn(SnapshotBytes::readFrom(path))))
{
}

std::vector<MachineSnapshot> RoomSnapshot::machinesIn(const NamedBlocks& blocks) {
  std::vector<MachineSnapshot> machines;
  while (blocks.has(nameOf(machines.size()))) {
    machines.push_back(MachineSnapshot(blocks.at(nameOf(machines.size()))));
  }
  return machines;
}

RoomSnapshot RoomSnapshot::from(const std::vector<unsigned char>& bytes) {
  return RoomSnapshot(NamedBlocks(blocksIn(bytes)));
}

RoomSnapshot RoomSnapshot::ofLanes(const Room& room, const std::vector<RoomSnapshot>& lanes) {
  std::map<int, const MachineSnapshot*> places;
  for (size_t lane = 0; lane < lanes.size(); lane++) {
    for (int index = 0; index < room.lanes().at(lane).size(); index++) {
      places[room.lanes()[lane].machine(index)] = &lanes[lane]._machines.at(SharedConversions::toIndex(index));
    }
  }
  std::vector<MachineSnapshot> machines;
  for (const auto& place : places) {
    machines.push_back(*place.second);
  }
  return RoomSnapshot(machines);
}

std::optional<RoomFile> RoomSnapshot::roomFileIn(const NamedBlocks& blocks) {
  if (!blocks.has(ROOM_DEMO) || !blocks.has(ROOM_JSON)) {
    return std::nullopt;
  }
  return RoomFile::at(Bytes::textOf(blocks.at(ROOM_DEMO)), Bytes::textOf(blocks.at(ROOM_JSON)));
}

SnapshotNotes RoomSnapshot::notesIn(const NamedBlocks& blocks) {
  return SnapshotNotes(textIn(blocks, DESCRIPTION), textIn(blocks, AUTHOR));
}

std::string RoomSnapshot::textIn(const NamedBlocks& blocks, const std::string& name) {
  return blocks.has(name) ? Bytes::textOf(blocks.at(name)) : "";
}

RoomSnapshot RoomSnapshot::withRoomFile(const RoomFile& file) const {
  return RoomSnapshot(_machines, file, _notes);
}

RoomSnapshot RoomSnapshot::withNotes(const SnapshotNotes& notes) const {
  return RoomSnapshot(_machines, _roomFile, notes);
}

const SnapshotNotes& RoomSnapshot::notes() const {
  return _notes;
}

RoomSnapshot RoomSnapshot::withMachines(const std::vector<MachineSnapshot>& machines) const {
  return RoomSnapshot(machines, _roomFile, _notes);
}

RoomSnapshot RoomSnapshot::withoutPROMs() const {
  std::vector<MachineSnapshot> machines;
  for (const MachineSnapshot& machine : _machines) {
    MachineSnapshot lighter(machine);
    lighter.removePROMs();
    machines.push_back(lighter);
  }
  return withMachines(machines);
}

const RoomFile& RoomSnapshot::roomFile() const {
  if (!_roomFile.has_value()) {
    throw std::runtime_error("this snapshot does not carry its room: open the room it was saved in and choose it there");
  }
  _roomFile->room();
  return *_roomFile;
}

RoomFile RoomSnapshot::roomFileOr(const RoomFile& today) const {
  return opensInItsOwnRoom() ? *_roomFile : today;
}

Room RoomSnapshot::roomOr(const Room& today) const {
  return opensInItsOwnRoom() ? atTheSavedAddress(_roomFile->room()) : today;
}

bool RoomSnapshot::opensInItsOwnRoom() const {
  return _roomFile.has_value() && _roomFile->isReadable();
}

Room RoomSnapshot::atTheSavedAddress(const Room& room) const {
  const Run& run = room.machine(0).run();
  if (!run.isOnUDPCable() || room.size() != 1 || _machines.size() != 1) {
    return room;
  }
  return Room(run.onHostAddress(HostAddress::of(_machines[0].hardware().hostAddress()))).withSnapshots(room.snapshots()).withSetup(room.setup());
}

std::string RoomSnapshot::nameOf(size_t machine) {
  return "Alto " + std::to_string(machine + 1);
}

std::vector<unsigned char> RoomSnapshot::blocksIn(const std::vector<unsigned char>& bytes) {
  const std::vector<unsigned char> signature = Bytes::ofText(SIGNATURE);
  if (bytes.size() < signature.size() || !(Bytes::part(bytes, 0, signature.size()) == signature)) {
    throw std::runtime_error("this is not a snapshot of Interim");
  }
  const size_t first = signature.size() + CHECKSUM_BYTES;
  if (bytes.size() < first || !(checksumOf(Bytes::part(bytes, first, bytes.size() - first)) == Bytes::part(bytes, signature.size(), CHECKSUM_BYTES))) {
    throw std::runtime_error("the snapshot is damaged");
  }
  return Bytes::part(bytes, first, bytes.size() - first);
}

std::vector<unsigned char> RoomSnapshot::checksumOf(const std::vector<unsigned char>& bytes) {
  CRC32                      checksum;
  std::vector<unsigned char> written;
  checksum.add(bytes);
  for (int shift = (SharedConversions::toInt(CHECKSUM_BYTES) - 1) * BYTE_BITS; shift >= 0; shift -= BYTE_BITS) {
    written.push_back(SharedConversions::toByte(Conversions::toInt(checksum.value() >> shift)));
  }
  return written;
}

std::vector<unsigned char> RoomSnapshot::bytes() const {
  NamedBlocks blocks;
  for (size_t machine = 0; machine < _machines.size(); machine++) {
    blocks.add(nameOf(machine), _machines[machine].bytes());
  }
  if (_roomFile.has_value()) {
    blocks.add(ROOM_DEMO, Bytes::ofText(_roomFile->demo()));
    blocks.add(ROOM_JSON, Bytes::ofText(_roomFile->json()));
  }
  if (!_notes.description().empty()) {
    blocks.add(DESCRIPTION, Bytes::ofText(_notes.description()));
  }
  if (!_notes.author().empty()) {
    blocks.add(AUTHOR, Bytes::ofText(_notes.author()));
  }
  const std::vector<unsigned char> written  = blocks.bytes();
  const std::vector<unsigned char> checksum = checksumOf(written);
  std::vector<unsigned char>       bytes    = Bytes::ofText(SIGNATURE);
  bytes.insert(bytes.end(), checksum.begin(), checksum.end());
  bytes.insert(bytes.end(), written.begin(), written.end());
  return bytes;
}

void RoomSnapshot::writeTo(const std::string& path) const {
  SnapshotBytes::writeTo(path, bytes());
}

std::string RoomSnapshot::countOf(int machines) {
  return machines == 1 ? "1 Alto" : std::to_string(machines) + " Altos";
}

int RoomSnapshot::size() const {
  return SharedConversions::toInt(_machines.size());
}

void RoomSnapshot::restoreScreen(int machine, FrameBuffer* screen) const {
  _machines.at(SharedConversions::toIndex(machine)).restoreScreen(screen);
}

bool RoomSnapshot::hasPROMs() const {
  for (const MachineSnapshot& machine : _machines) {
    if (!machine.hasPROMs()) {
      return false;
    }
  }
  return true;
}

void RoomSnapshot::requirePROMs(const Room& today, const InstalledPROMs& installed) const {
  const Room                          room     = roomOr(today);
  const std::vector<MachineSnapshot>& machines = machinesFor(room);
  for (int machine = 0; machine < room.size(); machine++) {
    machines[SharedConversions::toIndex(machine)].promsOr(installed.of(room.machine(machine).run()));
  }
}

std::string RoomSnapshot::refusalFor(const Room& room) const {
  if (size() != room.size()) {
    return "this snapshot has " + countOf(size()) + ", and the room has " + countOf(room.size());
  }
  for (size_t machine = 0; machine < _machines.size(); machine++) {
    const std::string difference = _machines[machine].hardware().differenceFrom(MachineHardware(room.machine(SharedConversions::toInt(machine)).run()));
    if (!difference.empty()) {
      return machineToldApart(machine) + " of this snapshot " + difference;
    }
  }
  return "";
}

std::string RoomSnapshot::machineToldApart(size_t machine) const {
  return isOnlyOneOnItsAddress(machine) ? "the Alto " + _machines[machine].hardware().hostAddress() : "the Alto number " + std::to_string(machine + 1);
}

bool RoomSnapshot::isOnlyOneOnItsAddress(size_t machine) const {
  int onTheAddress = 0;
  for (const MachineSnapshot& other : _machines) {
    if (other.hardware().hostAddress() == _machines[machine].hardware().hostAddress()) {
      onTheAddress++;
    }
  }
  return onTheAddress == 1;
}

const std::vector<MachineSnapshot>& RoomSnapshot::machinesFor(const Room& room) const {
  const std::string refusal = refusalFor(room);
  if (!refusal.empty()) {
    throw std::runtime_error(refusal);
  }
  return _machines;
}
