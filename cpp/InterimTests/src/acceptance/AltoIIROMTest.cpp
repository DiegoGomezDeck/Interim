#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_PROMS = !AltoIIPROMs::present();
static const int  ROM0_WORDS    = 1024;
static const int  CONSTANTS     = 256;
static const int  HEXADECIMAL   = 16;
static const int  OCTAL         = 8;

static std::string altoROMs() {
  return InterimResources::folder() + "/restricted/roms/alto-ii/altoROMs";
}

static std::string linesOf(const std::string& path) {
  std::ifstream     file(path);
  std::stringstream text;
  text << file.rdbuf();
  std::string lines = text.str();
  std::replace(lines.begin(), lines.end(), '\r', '\n');
  return lines;
}

static std::vector<unsigned int> dsmMicrocode() {
  const std::regex          listed("^([0-7]{4}) ([0-9a-f]{8}) ");
  std::istringstream        lines(linesOf(altoROMs() + "/dsm.txt"));
  std::vector<unsigned int> words(ROM0_WORDS, 0);
  std::string               line;
  std::smatch               match;
  while (std::getline(lines, line)) {
    if (std::regex_search(line, match, listed)) {
      words[std::stoul(match[1].str(), nullptr, OCTAL)] = (unsigned int) std::stoul(match[2].str(), nullptr, HEXADECIMAL);
    }
  }
  return words;
}

TEST_CASE("Alto II PROM images: the tests that need them run only when they are in resources/") {
  if (WITHOUT_PROMS) {
    MESSAGE("no Alto II PROM images in " << AltoIIPROMs::folder() << ": their tests are skipped (INTERIM_RESOURCES names another resources folder)");
  }
}

TEST_CASE("Alto II ROM0 assembled from the PROM images U55 to U62 is word for word the microcode alto_firmware's altoROMs/dsm.txt lists, the 16K variant of AltoIICode3.mu, which MU assembles to these 1024 words bit for bit" * doctest::skip(WITHOUT_PROMS || !std::filesystem::is_regular_file(altoROMs() + "/dsm.txt"))) {
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  std::vector<unsigned int> words;
  for (int address = 0; address < ROM0_WORDS; address++) {
    words.push_back(rom.word(address));
  }
  CHECK(words == dsmMicrocode());
}

TEST_CASE("Alto II constant ROM assembled from the PROM images C0 to C3 is word for word the one ContrAlto 2 loads (FNV-1a of its 256 words, from a ContrAlto dump)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned int   contrAltoHash = 0x4E461D48u;
  const PROMImageFiles proms(AltoIIPROMs::folder());
  const ConstantROM    rom(&proms);
  FNV1a                hash;
  for (int address = 0; address < CONSTANTS; address++) {
    hash.addWord16(rom.read(address));
  }
  CHECK(hash.hash() == contrAltoHash);
}

TEST_SUITE_END();
