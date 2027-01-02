#include "doctest.h"

#include "files/PROMImageFiles.hpp"
#include "microassembler/AssembleMicrocode.hpp"
#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/MicroAssembler.hpp"
#include "microassembler/mu/MuAssembler.hpp"
#include "platform/MuDefinitions.hpp"
#include "platform/TemporaryFolder.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>


static const std::string LOOP = ".task EMULATOR\nLOOP: T<- 5\nL<- T, :LOOP\n";

TEST_CASE("AssembleMicrocode writes the PROM images of a source in a folder that it makes, and says how much of the ROMs they fill") {
  const TemporaryFolder folder;
  const std::string     proms = folder.file("roms/loop");
  std::ostringstream    out;
  std::ostringstream    err;
  CHECK(AssembleMicrocode::run({folder.write("loop.mu", LOOP), proms}, out, err) == 0);
  CHECK(err.str() == "");
  CHECK(out.str() == "2 microinstructions of 1024, 1 constants of 124\n");
  const AssembledPROMs expected(MicroAssembler::assemble(LOOP));
  const PROMImageFiles written(proms);
  for (const std::string& prom : expected.names()) {
    REQUIRE(written.size(prom) == expected.size(prom));
    for (int address = 0; address < expected.size(prom); address++) {
      CHECK(written.read(prom, address) == expected.read(prom, address));
    }
  }
}

TEST_CASE("AssembleMicrocode reads the language of Xerox's Mu with --mu") {
  const TemporaryFolder folder;
  const std::string     proms = folder.file("loop");
  std::ostringstream    out;
  std::ostringstream    err;
  folder.write("Definitions.mu", MuDefinitions::text());
  const std::string source = folder.write("loop.mu", "#Definitions.mu;\nLOOP: T_5;\n L_T, :LOOP;\n");
  CHECK(AssembleMicrocode::run({"--mu", source, proms}, out, err) == 0);
  CHECK(err.str() == "");
  CHECK(out.str() == "2 microinstructions of 1024, 3 constants of 256\n");
  const AssembledPROMs expected(MuAssembler::assemble(source));
  const PROMImageFiles written(proms);
  for (const std::string& prom : expected.names()) {
    REQUIRE(written.size(prom) == expected.size(prom));
    for (int address = 0; address < expected.size(prom); address++) {
      CHECK(written.read(prom, address) == expected.read(prom, address));
    }
  }
}

TEST_CASE("AssembleMicrocode writes the .MB file of Mu with --mu when that is what it is to write, in the letters of the Alto or in small ones") {
  const TemporaryFolder folder;
  std::ostringstream    out;
  std::ostringstream    err;
  const std::string     source = folder.write("loop.mu", "$F$L016003,0,0;\nLOOP: F, :LOOP;\n");
  for (const std::string& name : {"binaries/loop.mb", "LOOP.MB"}) {
    CHECK(AssembleMicrocode::run({"--mu", source, folder.file(name)}, out, err) == 0);
    std::ifstream file(folder.file(name), std::ios::binary);
    CHECK(std::string(std::istreambuf_iterator<char>(file), {}) == MuAssembler::read(source).binary().bytes());
  }
  CHECK(err.str() == "");
  CHECK(out.str() == "1 microinstructions of 1024, 1 constants of 256\n1 microinstructions of 1024, 1 constants of 256\n");
}

TEST_CASE("AssembleMicrocode warns with --mu of what the hardware cannot do, and writes the same") {
  const TemporaryFolder folder;
  std::ostringstream    out;
  std::ostringstream    err;
  const std::string     source = folder.write("loop.mu", "$TASK$L016002,0,0;\n$BLOCK$L016003,0,0;\nLOOP: TASK;\n TASK;\n BLOCK, :LOOP;\n");
  CHECK(AssembleMicrocode::run({"--mu", source, folder.file("loop.mb")}, out, err) == 0);
  CHECK(err.str() == "assemble-microcode: " + source + ", warning, line 3: the microinstruction after a TASK cannot have another\n");
  CHECK(out.str() == "3 microinstructions of 1024, 1 constants of 256\n");
  CHECK(std::filesystem::file_size(folder.file("loop.mb")) == MuAssembler::read(source).binary().bytes().size());
}

TEST_CASE("AssembleMicrocode tells the line that it cannot assemble, fails and writes nothing") {
  const TemporaryFolder folder;
  const std::string     source = folder.write("wrong.mu", ".task EMULATOR\nLOOP: JUMP, :LOOP\n");
  std::ostringstream    out;
  std::ostringstream    err;
  CHECK(AssembleMicrocode::run({source, folder.file("roms")}, out, err) != 0);
  CHECK(err.str() == "assemble-microcode: " + source + ", line 2: unknown function JUMP\n");
  CHECK(!std::filesystem::exists(folder.file("roms")));
}

TEST_CASE("AssembleMicrocode tells how to use it, and that it cannot read a source") {
  std::ostringstream out;
  std::ostringstream err;
  CHECK(AssembleMicrocode::run({"alone.mu"}, out, err) != 0);
  CHECK(err.str() == "Usage: ./assemble-microcode.sh [--mu] <source.mu> <folder>\n       ./assemble-microcode.sh --mu <source.mu> <file.mb>\n");
  std::ostringstream ofOurLanguage;
  CHECK(AssembleMicrocode::run({"/nonexistent/Interim/a.mu", "/nonexistent/Interim/a.mb"}, out, ofOurLanguage) != 0);
  CHECK(ofOurLanguage.str() == err.str());
  std::ostringstream missing;
  CHECK(AssembleMicrocode::run({"/nonexistent/Interim/a.mu", "/nonexistent/Interim"}, out, missing) != 0);
  CHECK(missing.str() == "assemble-microcode: no microcode source /nonexistent/Interim/a.mu\n");
}
