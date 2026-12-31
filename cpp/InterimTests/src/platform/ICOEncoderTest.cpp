#include "doctest.h"

#include "images/ICOEncoder.hpp"

#include <vector>


TEST_CASE("ICOEncoder writes a header, an entry of 16 bytes for each picture, with its side, its bytes and where it starts, and the PNGs") {
  ICOEncoder encoder;
  encoder.add(16, { 1, 2, 3 });
  encoder.add(48, { 4, 5 });
  const std::vector<unsigned char> header = { 0, 0, 1, 0, 2, 0 };
  const std::vector<unsigned char> small  = { 16, 16, 0, 0, 1, 0, 32, 0, 3, 0, 0, 0, 38, 0, 0, 0 };
  const std::vector<unsigned char> large  = { 48, 48, 0, 0, 1, 0, 32, 0, 2, 0, 0, 0, 41, 0, 0, 0 };
  std::vector<unsigned char>       ico    = header;
  ico.insert(ico.end(), small.begin(), small.end());
  ico.insert(ico.end(), large.begin(), large.end());
  ico.insert(ico.end(), { 1, 2, 3, 4, 5 });
  CHECK(encoder.encoded() == ico);
}
