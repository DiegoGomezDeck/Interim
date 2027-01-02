#include "doctest.h"

#include "microassembler/mu/MuAssembler.hpp"
#include "microassembler/mu/MuProgram.hpp"
#include "platform/MuDefinitions.hpp"
#include "platform/TemporaryFolder.hpp"

#include <string>
#include <vector>


static std::vector<std::string> warningsOf(const std::string& program) {
  const TemporaryFolder folder;
  folder.write("Definitions.mu", MuDefinitions::text() + "$SWMODE$L016010,0,0;\n");
  return MuAssembler::read(folder.write("main.mu", "#Definitions.mu;\n" + program)).warnings();
}

static const std::vector<std::string> NONE = {};

TEST_CASE("MuProgram has no warning of microcode that the hardware can run") {
  CHECK(warningsOf("!1,2,ODD,EVEN;\nA: MAR_ X;\n SINK_ M7, SH=0;\n MD_ X, TASK, :ODD;\nODD: NOP, :A;\nEVEN: NOP, :A;\n") == NONE);
}

TEST_CASE("MuProgram warns of MD in the microinstruction after MAR_, and with it, as section 2.3 of the manual says") {
  CHECK(warningsOf("A: MAR_ X;\n MD_ Y;\n NOP, :A;\n") == std::vector<std::string>{"line 2: one microinstruction must come between MAR_ and MD"});
  CHECK(warningsOf("A: MAR_ X;\n T_ MD;\n NOP, :A;\n") == std::vector<std::string>{"line 2: one microinstruction must come between MAR_ and MD"});
  CHECK(warningsOf("A: MAR_ MD;\n NOP, :A;\n") == std::vector<std::string>{"line 2: MAR_ cannot take MD, which is of the previous reference"});
}

TEST_CASE("MuProgram does not take for MD a constant that its function reads from a place with the bus source of MD") {
  CHECK(warningsOf("$K$L0,012005,100;\nA: MAR_ X;\n T_ K;\n NOP, :A;\n") == NONE);
}

TEST_CASE("MuProgram warns of a TASK and of a branch in the microinstruction after a TASK, as section 2.4 of the manual says") {
  CHECK(warningsOf("A: TASK;\n TASK;\n NOP, :A;\n") == std::vector<std::string>{"line 2: the microinstruction after a TASK cannot have another"});
  CHECK(warningsOf("!1,2,B,C;\nA: TASK;\n SH=0;\n NOP, :B;\nB: NOP, :A;\nC: NOP, :A;\n") == std::vector<std::string>{"line 4: the microinstruction after a TASK cannot branch"});
  CHECK(warningsOf("$BUS$L024004,0,0;\nA: TASK;\n T_ X, BUS;\n NOP, :A;\n") == std::vector<std::string>{"line 4: the microinstruction after a TASK cannot branch"});
}

TEST_CASE("MuProgram lets an idle task wait with a TASK that goes to itself, as Xerox's BankMC.mu does") {
  CHECK(warningsOf("A: TASK, :A;\n") == NONE);
}

TEST_CASE("MuProgram looks for what it warns of at both targets of a branch") {
  CHECK(warningsOf("!1,2,B,C;\nA: SH=0;\n MAR_ X, :B;\nB: NOP, :A;\nC: T_ MD, :A;\n") == std::vector<std::string>{"line 4: one microinstruction must come between MAR_ and MD"});
}

TEST_CASE("MuProgram warns of a branch to an address with no microinstruction") {
  CHECK(warningsOf("!1776,1,B;\nA: SH=0;\n NOP, :B;\nB: NOP, :A;\n") == std::vector<std::string>{"line 4: a branch goes to address 1777, where there is no microinstruction"});
}

TEST_CASE("MuProgram has no warning of a branch that the address it goes to cannot take, as it ends in 1") {
  CHECK(warningsOf("!1777,1,B;\nA: SH=0;\n NOP, :B;\nB: NOP, :A;\n") == NONE);
}

TEST_CASE("MuProgram does not look past the microinstruction after a SWMODE, which goes on in another memory") {
  CHECK(warningsOf("A: SWMODE;\n TASK, :B;\nB: TASK, :C;\nC: NOP, :A;\n") == NONE);
}

TEST_CASE("MuProgram warns of a reference to a constant that has the RSELECT of a refresh, but not of one to R37") {
  CHECK(warningsOf("$K$L0,012370,100;\nA: MAR_ K;\n NOP, :A;\n") == std::vector<std::string>{"line 3: a reference to this constant is a refresh, as its RSELECT is 37"});
  CHECK(warningsOf("A: MAR_ 5;\n NOP, :A;\n") == NONE);
  CHECK(warningsOf("$R37$R37;\nA: MAR_ R37;\n NOP, :A;\n") == NONE);
}
