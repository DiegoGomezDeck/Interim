#include "AltoIMicrocodePROMs.hpp"

#include "words/Octal.hpp"


int AltoIMicrocodePROMs::page(int index) {
  return index / NIBBLES_PER_WORD;
}

int AltoIMicrocodePROMs::nibble(int index) {
  return index % NIBBLES_PER_WORD;
}

int AltoIMicrocodePROMs::proms() const {
  return PAGES * NIBBLES_PER_WORD;
}

std::string AltoIMicrocodePROMs::prom(int index) const {
  return Octal::text(page(index)) + Octal::text(nibble(index)) + "_23.BIN";
}

int AltoIMicrocodePROMs::nibbles() const {
  return NIBBLES;
}

int AltoIMicrocodePROMs::firstAddress(int index) const {
  return NIBBLES * page(index);
}

int AltoIMicrocodePROMs::firstBit(int index) const {
  return NIBBLE_BITS * nibble(index);
}
