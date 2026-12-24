#include "RoomSnapshot.hpp"

#include "HostAddress.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <zlib.h>


static const std::string SIGNATURE      = "Interim snapshot";
static const std::string ROOM_DEMO      = "room file";
static const std::string ROOM_JSON      = "room JSON";
static const std::string DESCRIPTION    = "description";
static const std::string AUTHOR         = "author";
static const size_t      CHECKSUM_BYTES = 4;
static const int         BYTE_BITS      = 8;

RoomSnapshot::RoomSnapshot(const std::vector<MachineSnapshot>& machines) :
  _machines(machines),
  _roomFile(),
  _notes()
{
}

RoomSnapshot::RoomSnapshot(const std::vector<unsigned char>& bytes) :
  _machines(),
  _roomFile(),
  _notes()
{
  const NamedBlocks blocks(blocksIn(bytes));
  _roomFile = roomFileIn(blocks);
  _notes    = notesIn(blocks);
  while (blocks.has(nameOf(_machines.size()))) {
    _machines.push_back(MachineSnapshot(blocks.at(nameOf(_machines.size()))));
  }
}

RoomSnapshot::RoomSnapshot(const std::string& path) :
  RoomSnapshot(bytesOf(path))
{
}

RoomSnapshot RoomSnapshot::ofLanes(const Room& room, const std::vector<RoomSnapshot>& lanes) {
  std::map<int, const MachineSnapshot*> places;
  for (size_t lane = 0; lane < lanes.size(); lane++) {
    for (int index = 0; index < room.lanes().at(lane).size(); index++) {
      places[room.lanes()[lane].machine(index)] = &lanes[lane]._machines.at((size_t) index);
    }
  }
  std::vector<MachineSnapshot> machines;
  for (const auto& [place, machine] : places) {
    machines.push_back(*machine);
  }
  return RoomSnapshot(machines);
}

std::vector<unsigned char> RoomSnapshot::bytesOf(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no snapshot file " + path);
  }
  return std::vector<unsigned char>((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

std::optional<RoomFile> RoomSnapshot::roomFileIn(const NamedBlocks& blocks) {
  if (!blocks.has(ROOM_DEMO) || !blocks.has(ROOM_JSON)) {
    return std::nullopt;
  }
  return RoomFile::at(textOf(blocks.at(ROOM_DEMO)), textOf(blocks.at(ROOM_JSON)));
}

SnapshotNotes RoomSnapshot::notesIn(const NamedBlocks& blocks) {
  return SnapshotNotes(textIn(blocks, DESCRIPTION), textIn(blocks, AUTHOR));
}

std::string RoomSnapshot::textIn(const NamedBlocks& blocks, const std::string& name) {
  return blocks.has(name) ? textOf(blocks.at(name)) : "";
}

std::string RoomSnapshot::textOf(const std::vector<unsigned char>& block) {
  return std::string(block.begin(), block.end());
}

std::vector<unsigned char> RoomSnapshot::blockOf(const std::string& text) {
  return std::vector<unsigned char>(text.begin(), text.end());
}

RoomSnapshot RoomSnapshot::withRoomFile(const RoomFile& file) const {
  RoomSnapshot autonomous(*this);
  autonomous._roomFile = file;
  return autonomous;
}

RoomSnapshot RoomSnapshot::withNotes(const SnapshotNotes& notes) const {
  RoomSnapshot noted(*this);
  noted._notes = notes;
  return noted;
}

const SnapshotNotes& RoomSnapshot::notes() const {
  return _notes;
}

RoomSnapshot RoomSnapshot::withMachines(const std::vector<MachineSnapshot>& machines) const {
  RoomSnapshot changed(machines);
  changed._roomFile = _roomFile;
  changed._notes    = _notes;
  return changed;
}

RoomSnapshot RoomSnapshot::withoutPROMs() const {
  std::vector<MachineSnapshot> machines = _machines;
  for (MachineSnapshot& machine : machines) {
    machine.removePROMs();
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
  return Room(run.onHostAddress(HostAddress::of(_machines[0].hardware().hostAddress()))).withSnapshots(room.snapshots());
}

std::string RoomSnapshot::nameOf(size_t machine) {
  return "Alto " + std::to_string(machine + 1);
}

std::vector<unsigned char> RoomSnapshot::blocksIn(const std::vector<unsigned char>& bytes) {
  if (bytes.size() < SIGNATURE.size() || !std::equal(SIGNATURE.begin(), SIGNATURE.end(), bytes.begin())) {
    throw std::runtime_error("this is not a snapshot of Interim");
  }
  const long                       checksum = (long) SIGNATURE.size();
  const long                       first    = std::min(checksum + (long) CHECKSUM_BYTES, (long) bytes.size());
  const std::vector<unsigned char> blocks(bytes.begin() + first, bytes.end());
  if (checksumOf(blocks) != std::vector<unsigned char>(bytes.begin() + checksum, bytes.begin() + first)) {
    throw std::runtime_error("the snapshot is damaged");
  }
  return blocks;
}

std::vector<unsigned char> RoomSnapshot::checksumOf(const std::vector<unsigned char>& bytes) {
  const unsigned long        checksum = crc32(0, bytes.data(), (unsigned int) bytes.size());
  std::vector<unsigned char> written;
  for (int shift = ((int) CHECKSUM_BYTES - 1) * BYTE_BITS; shift >= 0; shift -= BYTE_BITS) {
    written.push_back((unsigned char) (checksum >> shift));
  }
  return written;
}

std::vector<unsigned char> RoomSnapshot::bytes() const {
  NamedBlocks blocks;
  for (size_t machine = 0; machine < _machines.size(); machine++) {
    blocks.add(nameOf(machine), _machines[machine].bytes());
  }
  if (_roomFile.has_value()) {
    blocks.add(ROOM_DEMO, blockOf(_roomFile->demo()));
    blocks.add(ROOM_JSON, blockOf(_roomFile->json()));
  }
  if (!_notes.description().empty()) {
    blocks.add(DESCRIPTION, blockOf(_notes.description()));
  }
  if (!_notes.author().empty()) {
    blocks.add(AUTHOR, blockOf(_notes.author()));
  }
  const std::vector<unsigned char> written  = blocks.bytes();
  const std::vector<unsigned char> checksum = checksumOf(written);
  std::vector<unsigned char>       bytes(SIGNATURE.begin(), SIGNATURE.end());
  bytes.insert(bytes.end(), checksum.begin(), checksum.end());
  bytes.insert(bytes.end(), written.begin(), written.end());
  return bytes;
}

void RoomSnapshot::writeTo(const std::string& path) const {
  const std::vector<unsigned char> written = bytes();
  std::ofstream                    file(path, std::ios::binary);
  file.write((const char*) written.data(), (std::streamsize) written.size());
  file.close();
  if (!file) {
    throw std::runtime_error("cannot write the snapshot " + path);
  }
}

std::string RoomSnapshot::countOf(int machines) {
  return machines == 1 ? "1 Alto" : std::to_string(machines) + " Altos";
}

std::vector<std::unique_ptr<FrameBuffer>> RoomSnapshot::screens() const {
  std::vector<std::unique_ptr<FrameBuffer>> screens;
  for (const MachineSnapshot& machine : _machines) {
    screens.push_back(machine.screen());
  }
  return screens;
}

bool RoomSnapshot::hasPROMs() const {
  return std::all_of(_machines.begin(), _machines.end(), [](const MachineSnapshot& machine) { return machine.hasPROMs(); });
}

void RoomSnapshot::requirePROMs(const PROMImages& installed) const {
  for (const MachineSnapshot& machine : _machines) {
    machine.promsOr(installed);
  }
}

std::string RoomSnapshot::refusalFor(const Room& room) const {
  if ((int) _machines.size() != room.size()) {
    return "this snapshot has " + countOf((int) _machines.size()) + ", and the room has " + countOf(room.size());
  }
  for (size_t machine = 0; machine < _machines.size(); machine++) {
    const std::string difference = _machines[machine].hardware().differenceFrom(MachineHardware(room.machine((int) machine).run()));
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
  const std::string address = _machines[machine].hardware().hostAddress();
  return std::count_if(_machines.begin(), _machines.end(), [&address](const MachineSnapshot& other) { return other.hardware().hostAddress() == address; }) == 1;
}

const std::vector<MachineSnapshot>& RoomSnapshot::machinesFor(const Room& room) const {
  const std::string refusal = refusalFor(room);
  if (!refusal.empty()) {
    throw std::runtime_error(refusal);
  }
  return _machines;
}
