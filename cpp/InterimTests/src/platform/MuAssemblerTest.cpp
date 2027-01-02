#include "doctest.h"

#include "cpu/MicroInstruction.hpp"
#include "microassembler/MicroBinary.hpp"
#include "microassembler/mu/MuAssembler.hpp"
#include "platform/MuDefinitions.hpp"
#include "platform/TemporaryFolder.hpp"

#include <stdexcept>
#include <string>


static AssembledMicrocode assembled(const std::string& program) {
  const TemporaryFolder folder;
  folder.write("Definitions.mu", MuDefinitions::text());
  return MuAssembler::assemble(folder.write("main.mu", "#Definitions.mu;\n" + program));
}

static std::string refusalOf(const std::string& program) {
  try {
    assembled(program);
  }
  catch (const std::runtime_error& refusal) {
    return refusal.what();
  }
  return "assembled";
}

static MicroInstruction at(const AssembledMicrocode& microcode, int address) {
  return MicroInstruction(microcode.word(address));
}

TEST_CASE("MuAssembler goes on to the microinstruction below, or to the label named, before or after it") {
  const AssembledMicrocode microcode = assembled("!1,2,START,ODD;\nODD: T_5, :LATER;\nSTART: L_0;\n SH=0;\nLATER: TASK, :START;\n");
  CHECK(at(microcode, 1).next() == 3);
  CHECK(at(microcode, 0).next() == 2);
  CHECK(at(microcode, 2).next() == 3);
  CHECK(at(microcode, 3).next() == 0);
  CHECK(microcode.instructionCount() == 4);
  CHECK(microcode.word(4) == AssembledMicrocode::UNUSED_WORD);
}

TEST_CASE("MuAssembler keeps the constants of the program, and says how many there are") {
  const AssembledMicrocode microcode = assembled("$17$17;\nLOOP: T_17, :LOOP;\n");
  CHECK(microcode.constant(at(microcode, 0).constantAddress()) == 017);
  CHECK(microcode.constantCount() == 4);
  CHECK(microcode.constantRoom() == 256);
}

TEST_CASE("MuAssembler goes to an address that a symbol defines, as that of a microinstruction in another memory") {
  CHECK(at(assembled("TASK, :ELSEWHERE;\n"), 0).next() == 0124);
}

TEST_CASE("MuAssembler tells the line of what it refuses") {
  CHECK(refusalOf("\nA: JUMP, :A;\n") == "line 3: unknown function JUMP");
  CHECK(refusalOf("A: TASK, :B;\n") == "line 2: no microinstruction is B");
  CHECK(refusalOf("A: TASK;\n") == "line 2: nothing comes after the last microinstruction");
  CHECK(refusalOf("A: TASK, :B;\n!1,2,B,C;\n") == "line 3: B is named before its predefinition");
  CHECK(refusalOf("#More.mu;\n").find("line 2: no microcode source ") == 0);
}

TEST_CASE("MuAssembler makes the .MB file of Mu: the memories, what is used of them, and the names of registers, constants and addresses as the source brings them") {
  const TemporaryFolder    folder;
  const std::string        source    = folder.write("main.mu", "$X$R5;\n$ROM$L004124,0,0;\n$F$L016002,0,0;\n$5$5;\n$X$R6;\n!1,2,A,B;\nB: F, :D;\nC: F, :A;\nA: F;\nD: F, :C;\n");
  const AssembledMicrocode microcode = MuAssembler::assemble(source);
  MicroBinary              expected;
  expected.defineMemory(3, 16, "R");
  expected.defineMemory(1, 16, "CONSTANT");
  expected.writeConstant(0, 0);
  expected.writeConstant(1, 5);
  expected.defineMemory(2, 32, "INSTRUCTION");
  for (int address = 0; address < 4; address++) {
    expected.writeMicroInstruction(address, microcode.word(address));
  }
  expected.name(3, 6, "X");
  expected.name(2, 0124, "ROM");
  expected.name(1, 1, "5");
  expected.name(2, 0, "A");
  expected.name(2, 1, "B");
  expected.name(2, 3, "D");
  expected.name(2, 2, "C");
  CHECK(MuAssembler::read(source).binary().bytes() == expected.bytes());
}
