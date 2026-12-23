#include "SnapshotFile.hpp"

#include <zlib.h>


static const std::string SIGNATURE    = "Interim snapshot";
static const size_t      NUMBER_BYTES = 4;
static const int         BYTE_BITS    = 8;
static const size_t      SECTOR_BYTES = 534;

SnapshotFile::SnapshotFile(const std::string& bytes) :
  _blocks(blocksIn(bytes.substr(SIGNATURE.size() + NUMBER_BYTES)))
{
}

SnapshotFile::Blocks SnapshotFile::blocksIn(const std::string& bytes) {
  Blocks blocks;
  size_t at = 0;
  while (at < bytes.size()) {
    const std::string name = next(bytes, &at);
    blocks[name]           = next(bytes, &at);
  }
  return blocks;
}

std::string SnapshotFile::next(const std::string& bytes, size_t* at) {
  size_t length = 0;
  for (size_t index = 0; index < NUMBER_BYTES; index++) {
    length = length << BYTE_BITS | (unsigned char) bytes.at(*at + index);
  }
  const std::string found = bytes.substr(*at + NUMBER_BYTES, length);
  *at += NUMBER_BYTES + length;
  return found;
}

std::string SnapshotFile::bytesOf(const Blocks& blocks) {
  std::string bytes;
  for (const auto& [name, content] : blocks) {
    bytes += number(name.size()) + name + number(content.size()) + content;
  }
  return bytes;
}

std::string SnapshotFile::number(unsigned long value) {
  std::string written;
  for (int shift = ((int) NUMBER_BYTES - 1) * BYTE_BITS; shift >= 0; shift -= BYTE_BITS) {
    written.push_back((char) (value >> shift));
  }
  return written;
}

std::string SnapshotFile::compressed(const std::string& bytes) {
  uLongf      size = compressBound(bytes.size());
  std::string written(size, '\0');
  compress((Bytef*) written.data(), &size, (const Bytef*) bytes.data(), bytes.size());
  written.resize(size);
  return written;
}

std::string SnapshotFile::inflated(const std::string& bytes, size_t size) {
  uLongf      read = size;
  std::string written(size, '\0');
  uncompress((Bytef*) written.data(), &read, (const Bytef*) bytes.data(), bytes.size());
  return written;
}

SnapshotFile::Blocks SnapshotFile::changesOf(const std::string& pack, const std::string& original) {
  Blocks changes = { { "original", std::to_string(crc32(0, (const Bytef*) original.data(), (uInt) original.size())) } };
  for (size_t at = 0; at < original.size(); at += SECTOR_BYTES) {
    if (pack.compare(at, SECTOR_BYTES, original, at, SECTOR_BYTES) != 0) {
      changes[std::to_string(at / SECTOR_BYTES)] = pack.substr(at, SECTOR_BYTES);
    }
  }
  return changes;
}

void SnapshotFile::keepOnlyChangesOf(const std::string& alto, const std::string& drive, const std::string& original) {
  Blocks machine              = blocksIn(_blocks.at(alto));
  machine[drive + " changes"] = compressed(bytesOf(changesOf(inflated(machine.at(drive), original.size()), original)));
  machine.erase(drive);
  _blocks[alto] = bytesOf(machine);
}

void SnapshotFile::carryRoom(const std::string& demo, const std::string& json) {
  _blocks["room file"] = demo;
  _blocks["room JSON"] = json;
}

void SnapshotFile::carryPROMs(const std::map<std::string, std::string>& proms) {
  for (auto& [name, content] : _blocks) {
    if (name.rfind("Alto ", 0) == 0) {
      Blocks alto   = blocksIn(content);
      alto["PROMs"] = compressed(bytesOf(proms));
      content       = bytesOf(alto);
    }
  }
}

std::string SnapshotFile::bytes() const {
  const std::string blocks = bytesOf(_blocks);
  return SIGNATURE + number(crc32(0, (const Bytef*) blocks.data(), (uInt) blocks.size())) + blocks;
}
