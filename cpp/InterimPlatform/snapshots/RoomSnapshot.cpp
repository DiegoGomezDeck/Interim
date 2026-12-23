#include "RoomSnapshot.hpp"

#include "snapshots/NamedBlocks.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <zlib.h>


static const std::string SIGNATURE      = "Interim snapshot";
static const size_t      CHECKSUM_BYTES = 4;
static const int         BYTE_BITS      = 8;

RoomSnapshot::RoomSnapshot(const std::vector<MachineSnapshot>& machines) :
  _machines(machines)
{
}

RoomSnapshot::RoomSnapshot(const std::vector<unsigned char>& bytes) :
  _machines()
{
  const NamedBlocks blocks(blocksIn(bytes));
  while (blocks.has(nameOf(_machines.size()))) {
    _machines.push_back(MachineSnapshot(blocks.at(nameOf(_machines.size()))));
  }
}

RoomSnapshot::RoomSnapshot(const std::string& path) :
  RoomSnapshot(bytesOf(path))
{
}

std::vector<unsigned char> RoomSnapshot::bytesOf(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no snapshot file " + path);
  }
  return std::vector<unsigned char>((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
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
