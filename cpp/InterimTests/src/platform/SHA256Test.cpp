#include "doctest.h"

#include "platform/SHA256.hpp"

#include <string>
#include <vector>


static std::vector<unsigned char> bytesOf(const std::string& text) {
  return std::vector<unsigned char>(text.begin(), text.end());
}

TEST_CASE("SHA256 hashes \"abc\", one block, to ba7816bf...15ad, as the ContrAlto 2 oracle hashes its sheets (FIPS 180-4, example SHA-256)") {
  CHECK(SHA256::hexOf(bytesOf("abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}

TEST_CASE("SHA256 hashes nothing to e3b0c442...b855 and a message of two blocks to 248d6a61...06c1 (FIPS 180-4 examples)") {
  CHECK(SHA256::hexOf(bytesOf("")) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  CHECK(SHA256::hexOf(bytesOf("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq")) == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
}
