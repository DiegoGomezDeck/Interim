#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/PackFileWords.hpp"
#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/mu/MuAssembler.hpp"
#include "platform/TemporaryFolder.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const std::string SOURCES         = InterimResources::folder() + "/restricted/microcode/";
static const std::string EMPTY_DISPATCH  = "ACSOURCE.OLD";
static const bool        WITHOUT_SOURCES = !AltoIIPROMs::present() || !std::filesystem::is_regular_file(SOURCES + "AltoIICode3.mu");

static std::string sourceFor16KChipsIn(const TemporaryFolder& folder) {
  std::filesystem::copy_file(SOURCES + "AltoIICode3.mu", folder.file("AltoIICode3.mu"));
  std::filesystem::copy_file(SOURCES + "AltoConsts23.mu", folder.file("AltoConsts23.mu"));
  std::filesystem::copy_file(SOURCES + "AltoIIMRT16K.mu", folder.file("AltoIIMRT.mu"));
  return folder.file("AltoIICode3.mu");
}

TEST_CASE("MuAssembler makes of Xerox's own sources, AltoIICode3.mu with the memory refresh of 16K chips, the PROMs that the Alto II has" * doctest::skip(WITHOUT_SOURCES)) {
  const TemporaryFolder folder;
  const AssembledPROMs  assembled(MuAssembler::assemble(sourceFor16KChipsIn(folder)));
  const PROMImageFiles  dumped(AltoIIPROMs::folder());
  for (const std::string& prom : assembled.names()) {
    if (prom != EMPTY_DISPATCH) {
      CAPTURE(prom);
      int differences = 0;
      for (int address = 0; address < assembled.size(prom); address++) {
        differences += assembled.read(prom, address) != dumped.read(prom, address) ? 1 : 0;
      }
      CHECK(differences == 0);
    }
  }
}

TEST_CASE("MuAssembler makes of the same sources, byte for byte, the file AltoIICode3XM.MB that Xerox's Mu left on diag.dsk" * doctest::skip(WITHOUT_SOURCES || !AltoIIDisks::present("diag.dsk"))) {
  const TemporaryFolder folder;
  const DiskPackFile    pack(AltoIIDisks::path("diag.dsk"));
  const std::string     ours    = MuAssembler::read(sourceFor16KChipsIn(folder)).binary().bytes();
  const std::string     ofXerox = PackFileWords::bytesOf(pack, "ALTOIICODE3XM.MB");
  CHECK(ours.size() == 26854);
  CHECK((ours == ofXerox));
}

TEST_SUITE_END();
