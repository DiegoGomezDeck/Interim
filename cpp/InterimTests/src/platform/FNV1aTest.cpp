#include "doctest.h"

#include "hashing/FNV1a.hpp"

#include <string>


static const int ONE_BYTE = 1;

static unsigned int hashOf(const std::string& text) {
  FNV1a hash;
  for (char byte : text) {
    hash.add((unsigned char) byte, ONE_BYTE);
  }
  return hash.hash();
}

TEST_CASE("FNV1a of nothing is the 32-bit FNV offset basis, 811C9DC5 hex") {
  CHECK(hashOf("") == 0x811C9DC5u);
}

TEST_CASE("FNV1a of \"a\" is E40C292C hex, the published 32-bit FNV-1a test vector") {
  CHECK(hashOf("a") == 0xE40C292Cu);
}

TEST_CASE("FNV1a of \"foobar\" is BF9CF968 hex, the published 32-bit FNV-1a test vector") {
  CHECK(hashOf("foobar") == 0xBF9CF968u);
}

TEST_CASE("FNV1a adds a 16-bit word as its two bytes, most significant first") {
  FNV1a word;
  FNV1a bytes;
  word.addWord16(0x1234u);
  bytes.add(0x12u, ONE_BYTE);
  bytes.add(0x34u, ONE_BYTE);
  CHECK(word.hash() == bytes.hash());
}
