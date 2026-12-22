#include "doctest.h"

#include "files/Deflater.hpp"
#include "files/Inflater.hpp"

#include <stdexcept>
#include <vector>


static const size_t SEVERAL_CHUNKS = 200001;

static std::vector<unsigned char> uneven(size_t count) {
  std::vector<unsigned char> bytes;
  unsigned int               value = 1;
  for (size_t index = 0; index < count; index++) {
    value = value * 1103515245u + 12345u;
    bytes.push_back((unsigned char) (value >> 16));
  }
  return bytes;
}

TEST_CASE("Inflater gives back the bytes a Deflater compressed, none, few, or more than the chunk they work with") {
  CHECK(Inflater::inflated(Deflater::compressed({})) == std::vector<unsigned char>());
  CHECK(Inflater::inflated(Deflater::compressed({1, 2, 3})) == std::vector<unsigned char>({1, 2, 3}));
  CHECK(Inflater::inflated(Deflater::compressed(uneven(SEVERAL_CHUNKS))) == uneven(SEVERAL_CHUNKS));
  CHECK(Inflater::inflated(Deflater::compressed(uneven(1 << 16))) == uneven(1 << 16));
}

TEST_CASE("Deflater compresses bytes added part by part, and Inflater reads them part by part, so neither needs them all in memory: a million bytes of 0 take under 2000") {
  const std::vector<unsigned char> zeros(1000, 0);
  std::vector<unsigned char>       part(700, 1);
  Deflater                         deflater;
  for (int count = 0; count < 1000; count++) {
    deflater.add(zeros);
  }
  const std::vector<unsigned char> compressed = deflater.finish();
  CHECK(compressed.size() < 2000);
  Inflater inflater(compressed);
  size_t   read = 0;
  while (inflater.read(part.data(), part.size()) == part.size()) {
    REQUIRE(part == std::vector<unsigned char>(part.size(), 0));
    read += part.size();
  }
  CHECK(read == 1000000 / part.size() * part.size());
}

TEST_CASE("Inflater refuses bytes that are not compressed, or are cut short") {
  std::vector<unsigned char> cut = Deflater::compressed(uneven(1000));
  cut.resize(cut.size() / 2);
  CHECK_THROWS_WITH_AS(Inflater::inflated({1, 2, 3}), "the compressed bytes are damaged", std::runtime_error);
  CHECK_THROWS_WITH_AS(Inflater::inflated(cut), "the compressed bytes are damaged", std::runtime_error);
}
