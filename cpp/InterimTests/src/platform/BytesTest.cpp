#include "doctest.h"

#include "files/Bytes.hpp"

#include <string>
#include <vector>


TEST_CASE("Bytes of a text are its UTF-8, and give the text back") {
  const std::vector<unsigned char> bytes = Bytes::ofText("a\xC3\xB1o");
  CHECK(bytes == std::vector<unsigned char>({ 'a', 0xC3, 0xB1, 'o' }));
  CHECK(Bytes::textOf(bytes) == "a\xC3\xB1o");
  CHECK(Bytes::textOf(Bytes::ofText("")) == "");
}

TEST_CASE("Bytes copies the part of a list of bytes from an index, with a count, none of them too") {
  const std::vector<unsigned char> bytes = { 1, 2, 3, 4 };
  CHECK(Bytes::part(bytes, 1, 2) == std::vector<unsigned char>({ 2, 3 }));
  CHECK(Bytes::part(bytes, 4, 0) == std::vector<unsigned char>());
}
