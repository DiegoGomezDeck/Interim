#include "doctest.h"

#include "demos/CommittedMicrocode.hpp"
#include "files/PROMImageFiles.hpp"
#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/MicroAssembler.hpp"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>


static std::vector<std::string> filesIn(const std::string& folder) {
  std::vector<std::string> names;
  for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(folder)) {
    names.push_back(entry.path().filename().string());
  }
  std::sort(names.begin(), names.end());
  return names;
}

static std::string bytesOf(const PROMImages& proms, const std::string& prom) {
  std::string bytes;
  for (int address = 0; address < proms.size(prom); address++) {
    bytes.push_back((char) proms.read(prom, address));
  }
  return bytes;
}

TEST_CASE("The PROM images of resources/roms/ are those that ./assemble-microcode.sh makes of the sources of microcode/") {
  for (const std::string microcode : { "pi", "sieve" }) {
    CAPTURE(microcode);
    const AssembledPROMs assembled(MicroAssembler::assemble(CommittedMicrocode::source(microcode)));
    const PROMImageFiles committed(CommittedMicrocode::romFolder(microcode));
    CHECK(filesIn(CommittedMicrocode::romFolder(microcode)) == assembled.names());
    for (const std::string& prom : assembled.names()) {
      CAPTURE(prom);
      CHECK(bytesOf(committed, prom) == bytesOf(assembled, prom));
    }
  }
}
