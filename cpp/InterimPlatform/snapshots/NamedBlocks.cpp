#include "NamedBlocks.hpp"

#include <stdexcept>


NamedBlocks::NamedBlocks() :
  _blocks()
{
}

NamedBlocks::NamedBlocks(const std::vector<unsigned char>& bytes) :
  _blocks()
{
  size_t at = 0;
  while (at < bytes.size()) {
    const std::vector<unsigned char> name = next(bytes, &at);
    add(std::string(name.begin(), name.end()), next(bytes, &at));
  }
}

std::vector<unsigned char> NamedBlocks::next(const std::vector<unsigned char>& bytes, size_t* at) {
  const size_t first = *at + LENGTH_BYTES;
  if (first > bytes.size() || lengthAt(bytes, *at) > bytes.size() - first) {
    throw std::runtime_error("the snapshot is cut short");
  }
  *at = first + lengthAt(bytes, *at);
  return std::vector<unsigned char>(bytes.begin() + (long) first, bytes.begin() + (long) *at);
}

size_t NamedBlocks::lengthAt(const std::vector<unsigned char>& bytes, size_t at) {
  size_t length = 0;
  for (size_t index = at; index < at + LENGTH_BYTES; index++) {
    length = (length << BYTE_BITS) | bytes[index];
  }
  return length;
}

void NamedBlocks::add(const std::string& name, const std::vector<unsigned char>& block) {
  _blocks[name] = block;
}

void NamedBlocks::remove(const std::string& name) {
  _blocks.erase(name);
}

bool NamedBlocks::has(const std::string& name) const {
  return _blocks.count(name) != 0;
}

const std::vector<unsigned char>& NamedBlocks::at(const std::string& name) const {
  if (!has(name)) {
    throw std::runtime_error("the snapshot has no " + name);
  }
  return _blocks.at(name);
}

std::vector<unsigned char> NamedBlocks::bytes() const {
  std::vector<unsigned char> bytes;
  for (const auto& block : _blocks) {
    append(std::vector<unsigned char>(block.first.begin(), block.first.end()), &bytes);
    append(block.second, &bytes);
  }
  return bytes;
}

void NamedBlocks::append(const std::vector<unsigned char>& part, std::vector<unsigned char>* bytes) {
  for (int shift = (LENGTH_BYTES - 1) * BYTE_BITS; shift >= 0; shift -= BYTE_BITS) {
    bytes->push_back((unsigned char) (part.size() >> shift));
  }
  bytes->insert(bytes->end(), part.begin(), part.end());
}
