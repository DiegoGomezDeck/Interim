#include "MuAddresses.hpp"

#include "microassembler/MicroText.hpp"
#include "microassembler/mu/MuNumber.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>


static const size_t BLOCK_NUMBERS = 2;
static const size_t MASK_NUMBERS  = 3;

static std::vector<std::string> namesAfter(size_t numbers, const std::vector<std::string>& parts) {
  return std::vector<std::string>(parts.begin() + (std::ptrdiff_t) numbers, parts.end());
}

static std::vector<std::string> partsOf(const std::string& declaration, size_t numbers) {
  const std::vector<std::string> parts = MicroText::split(declaration.substr(1), ",");
  if (parts.size() <= numbers) {
    throw std::invalid_argument("an address predefinition with no names");
  }
  return parts;
}

static int pastTheHighestBitOf(int mask) {
  int bit = 0;
  while (mask >> bit != 0) {
    bit++;
  }
  return 1 << bit;
}

static int successorUnder(int mask, int address) {
  const int fixed     = address & ~mask;
  const int successor = ((address | ~mask) + 1) & mask;
  return successor == 0 ? fixed + pastTheHighestBitOf(mask) : fixed | successor;
}

static std::vector<int> successive(int start, int mask, size_t count) {
  std::vector<int> slots = {start};
  while (slots.size() < count) {
    slots.push_back(successorUnder(mask, slots.back()));
  }
  return slots;
}

static std::vector<int> block(int start, int size) {
  std::vector<int> slots((size_t) size);
  std::iota(slots.begin(), slots.end(), start);
  return slots;
}

static std::vector<std::string> namesForPlaces(std::vector<std::string> names, size_t places) {
  while (names.size() > places && names.back().empty()) {
    names.pop_back();
  }
  if (names.size() > places) {
    throw std::invalid_argument("more names than places for them");
  }
  return names;
}

MuAddresses::MuAddresses() :
  _addresses(),
  _mentioned(),
  _placed(),
  _isTaken((size_t) COUNT, false)
{
}

std::vector<std::string> MuAddresses::namesInBlock(const std::string& declaration) {
  return namesAfter(BLOCK_NUMBERS, partsOf(declaration, BLOCK_NUMBERS));
}

std::vector<std::string> MuAddresses::namesUnderMasks(const std::string& declaration) {
  return namesAfter(MASK_NUMBERS, partsOf(declaration, MASK_NUMBERS));
}

void MuAddresses::predefine(const std::string& declaration) {
  const std::vector<std::string> parts = partsOf(declaration, BLOCK_NUMBERS);
  const int                      mask  = MuNumber::valueOf(parts[0]);
  const int                      size  = MuNumber::valueOf(parts[1]);
  const std::vector<std::string> names = namesForPlaces(namesAfter(BLOCK_NUMBERS, parts), (size_t) size);
  for (int start = 0; start + size <= COUNT; start++) {
    if (((start + size - 1) & mask) == mask && placeWhereFree(names, block(start, size))) {
      return;
    }
  }
  throw std::invalid_argument("no free addresses for " + declaration);
}

void MuAddresses::predefineUnderMasks(const std::string& declaration) {
  const std::vector<std::string> parts   = partsOf(declaration, MASK_NUMBERS);
  const int                      varying = MuNumber::valueOf(parts[0]);
  const int                      fixed   = MuNumber::valueOf(parts[1]);
  const int                      initial = MuNumber::valueOf(parts[2]);
  const std::vector<std::string> names   = namesAfter(MASK_NUMBERS, parts);
  for (int start = 0; start < COUNT; start++) {
    if ((start & fixed) == initial && placeWhereFree(names, successive(start, varying, names.size()))) {
      return;
    }
  }
  throw std::invalid_argument("no free addresses for " + declaration);
}

bool MuAddresses::placeWhereFree(const std::vector<std::string>& names, const std::vector<int>& slots) {
  const bool areFree = std::all_of(slots.begin(), slots.end(), [this](int slot) { return isFree(slot); });
  if (areFree) {
    place(names, slots);
  }
  return areFree;
}

bool MuAddresses::isFree(int address) const {
  return address < COUNT && !_isTaken[(size_t) address];
}

void MuAddresses::place(const std::vector<std::string>& names, const std::vector<int>& slots) {
  for (size_t slot = 0; slot < names.size(); slot++) {
    if (!names[slot].empty()) {
      if (_mentioned.count(names[slot]) != 0 || _addresses.count(names[slot]) != 0) {
        throw std::invalid_argument(names[slot] + " is named before its predefinition");
      }
      _addresses[names[slot]] = take(slots[slot]);
    }
  }
}

int MuAddresses::take(int address) {
  _isTaken[(size_t) address] = true;
  return address;
}

void MuAddresses::mention(const std::string& label) {
  _mentioned.insert(label);
}

int MuAddresses::place(const std::string& label) {
  if (!label.empty() && !_placed.insert(label).second) {
    throw std::invalid_argument("two microinstructions are " + label);
  }
  const std::map<std::string, int>::const_iterator predefined = _addresses.find(label);
  if (predefined != _addresses.end()) {
    return predefined->second;
  }
  for (int address = 0; address < COUNT; address++) {
    if (isFree(address)) {
      if (!label.empty()) {
        _addresses[label] = address;
      }
      return take(address);
    }
  }
  throw std::invalid_argument("no room for one more microinstruction");
}

int MuAddresses::addressOf(const std::string& label) const {
  const std::map<std::string, int>::const_iterator found = _addresses.find(label);
  if (found == _addresses.end()) {
    throw std::invalid_argument("no microinstruction is " + label);
  }
  return found->second;
}
