#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "files/PROMImageFiles.hpp"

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

static std::vector<unsigned short> listedConstants() {
  const std::regex            octal("\\b0[0-7]{7}\\b");
  const std::string           lines = linesOf(altoROMs() + "/convconstsV3");
  std::vector<unsigned short> constants;
  for (std::sregex_iterator listed(lines.begin(), lines.end(), octal); listed != std::sregex_iterator() && (int) constants.size() < CONSTANTS; ++listed) {
    constants.push_back((unsigned short) std::stoul(listed->str(), nullptr, OCTAL));
  }
  return constants;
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

TEST_CASE("Alto II constant ROM assembled from the PROM images C0 to C3 is word for word the 256 constants alto_firmware's altoROMs/convconstsV3 lists, those AltoConsts23.mu and AltoIICode3.mu assemble to" * doctest::skip(WITHOUT_PROMS || !std::filesystem::is_regular_file(altoROMs() + "/convconstsV3"))) {
  const PROMImageFiles        proms(AltoIIPROMs::folder());
  const ConstantROM           rom(&proms);
  std::vector<unsigned short> words;
  for (int address = 0; address < CONSTANTS; address++) {
    words.push_back(rom.read(address));
  }
  CHECK(words == listedConstants());
}

TEST_SUITE_END();
