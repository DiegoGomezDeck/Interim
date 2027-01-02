#include "doctest.h"

#include "cpu/MicroInstruction.hpp"
#include "microassembler/AssembledMicrocode.hpp"
#include "microassembler/MicroAssembler.hpp"

#include <stdexcept>
#include <string>


static const int EMULATOR_START = 0;

static const std::string EMULATOR = ".task EMULATOR\n";

static MicroInstruction instructionOf(const std::string& clauses) {
  return MicroInstruction(MicroAssembler::assemble(EMULATOR + ".register X 5\n.register S 41B\nLOOP: " + clauses + ", :LOOP").word(EMULATOR_START));
}

static std::string refusalOf(const std::string& source) {
  try {
    MicroAssembler::assemble(source);
  }
  catch (const std::runtime_error& refusal) {
    return refusal.what();
  }
  return "assembled";
}

static std::string refusalOfInstruction(const std::string& clauses) {
  return refusalOf(EMULATOR + ".register X 5\n.register S 41B\nLOOP: " + clauses + ", :LOOP");
}

TEST_CASE("MicroAssembler reads an R register onto the bus and loads L and MAR from the ALU, as the fields of section 2.1 of the manual say") {
  const MicroInstruction instruction = instructionOf("MAR<- L<- X + T");
  CHECK(instruction.rsel() == 5);
  CHECK(instruction.bs() == BusSource::READ_R);
  CHECK(instruction.aluf() == ALUFunction::BUS_PLUS_T);
  CHECK(instruction.f1() == SpecialFunction1::LOAD_MAR);
  CHECK(instruction.f2() == SpecialFunction2::NONE);
  CHECK(instruction.loadL());
  CHECK(!instruction.loadT());
}

TEST_CASE("MicroAssembler leaves the bus with no source when no clause names one") {
  const MicroInstruction instruction = instructionOf("BLOCK");
  CHECK(instruction.bs() == BusSource::NONE);
  CHECK(instruction.f1() == SpecialFunction1::BLOCK);
  CHECK(!instruction.loadL());
  CHECK(instructionOf("NOP").word() == instructionOf("BLOCK").word() - instructionOf("BLOCK").f1Alone().word());
}

TEST_CASE("MicroAssembler knows the ALU functions of the manual by what they compute") {
  CHECK(instructionOf("L<- X").aluf() == ALUFunction::BUS);
  CHECK(instructionOf("L<- T").aluf() == ALUFunction::T);
  CHECK(instructionOf("L<- X OR T").aluf() == ALUFunction::BUS_OR_T);
  CHECK(instructionOf("L<- X AND T").aluf() == ALUFunction::BUS_AND_T);
  CHECK(instructionOf("L<- X XOR T").aluf() == ALUFunction::BUS_XOR_T);
  CHECK(instructionOf("L<- X + 1").aluf() == ALUFunction::BUS_PLUS_1);
  CHECK(instructionOf("L<- X - 1").aluf() == ALUFunction::BUS_MINUS_1);
  CHECK(instructionOf("L<- X - T").aluf() == ALUFunction::BUS_MINUS_T);
  CHECK(instructionOf("L<- X - T - 1").aluf() == ALUFunction::BUS_MINUS_T_MINUS_1);
  CHECK(instructionOf("L<- X + T + 1").aluf() == ALUFunction::BUS_PLUS_T_PLUS_1);
  CHECK(instructionOf("L<- X AND NOT T").aluf() == ALUFunction::BUS_AND_NOT_T);
}

TEST_CASE("MicroAssembler loads T, and only with a function whose result T takes from the ALU when it is not the bus itself") {
  CHECK(instructionOf("T<- X").loadT());
  CHECK(instructionOf("T<- X OR T").aluf() == ALUFunction::BUS_OR_T);
  CHECK(refusalOfInstruction("T<- X + T") == "line 4: T takes the bus, not the ALU's result, with X + T");
}

TEST_CASE("MicroAssembler has the AND whose result T takes from the ALU, BUS.T in the manual") {
  const MicroInstruction instruction = instructionOf("T<- X . T");
  CHECK(instruction.aluf() == ALUFunction::BUS_DOT_T);
  CHECK(instruction.loadT());
}

TEST_CASE("MicroAssembler loads an R register from the shifter and an S register from M") {
  const MicroInstruction shifted = instructionOf("X<- L RSH 1");
  CHECK(shifted.rsel() == 5);
  CHECK(shifted.bs() == BusSource::LOAD_R);
  CHECK(shifted.f1() == SpecialFunction1::L_RSH_1);
  CHECK(instructionOf("X<- L LSH 1").f1() == SpecialFunction1::L_LSH_1);
  CHECK(instructionOf("X<- L LCY 8").f1() == SpecialFunction1::L_LCY_8);
  CHECK(instructionOf("X<- L").f1() == SpecialFunction1::NONE);
  const MicroInstruction loaded = instructionOf("S<- M");
  CHECK(loaded.rsel() == 1);
  CHECK(loaded.bs() == BusSource::TASK_SPECIFIC_4);
  CHECK(refusalOfInstruction("X<- M") == "line 4: an R register is loaded from L");
  CHECK(refusalOfInstruction("S<- L") == "line 4: an S register is loaded from M");
}

TEST_CASE("MicroAssembler reads S registers and M, and stores the bus in memory") {
  CHECK(instructionOf("T<- S").bs() == BusSource::TASK_SPECIFIC_3);
  CHECK(instructionOf("T<- S").rsel() == 1);
  const MicroInstruction stores = instructionOf("MD<- M");
  CHECK(stores.f2() == SpecialFunction2::LOAD_MD);
  CHECK(stores.bs() == BusSource::TASK_SPECIFIC_3);
  CHECK(stores.rsel() == 0);
  CHECK(instructionOf("L<- MD OR T").bs() == BusSource::READ_MD);
  CHECK(refusalOfInstruction("MD<- X + T") == "line 4: MD takes the bus, not the ALU's result");
}

TEST_CASE("MicroAssembler refuses a microinstruction that uses one field for two things") {
  CHECK(refusalOfInstruction("T<- X, MD<- S") == "line 4: the microinstruction uses BS twice");
  CHECK(refusalOfInstruction("TASK, X<- L LSH 1") == "line 4: the microinstruction uses F1 twice");
  CHECK(refusalOfInstruction("MAR<- MD<- X") == "line 4: MAR<- and MD<- in one microinstruction refer to the extended memory");
}

TEST_CASE("MicroAssembler refuses what it does not know, with its line") {
  CHECK(refusalOfInstruction("L<- Y") == "line 4: unknown name Y");
  CHECK(refusalOfInstruction("Y<- L") == "line 4: unknown destination Y");
  CHECK(refusalOfInstruction("JUMP") == "line 4: unknown function JUMP");
  CHECK(refusalOf(".task EMULATOR\n\n.word 5\n") == "line 3: unknown directive .word");
  CHECK(refusalOf("L<- T, :0") == "line 1: a microinstruction before any .task");
}

TEST_CASE("MicroAssembler lays the constants out itself, apart from the bus sources, and reads each with the function field that is free") {
  const AssembledMicrocode microcode = MicroAssembler::assemble(EMULATOR + ".constant MASK 17B\nLOOP: T<- MASK\nL<- 100000B, TASK\nMD<- 15, :LOOP");
  const MicroInstruction   first(microcode.word(0));
  const MicroInstruction   second(microcode.word(first.next()));
  const MicroInstruction   third(microcode.word(second.next()));
  CHECK(first.f1() == SpecialFunction1::CONSTANT);
  CHECK(second.f2() == SpecialFunction2::CONSTANT);
  CHECK(microcode.constant(first.constantAddress()) == 017);
  CHECK(microcode.constant(second.constantAddress()) == 0100000);
  CHECK(third.constantAddress() == first.constantAddress());
  CHECK(microcode.constantCount() == 2);
  for (int rselect = 0; rselect < 32; rselect++) {
    for (int source = (int) BusSource::TASK_SPECIFIC_4; source <= (int) BusSource::READ_DISP; source++) {
      CHECK(microcode.constant(rselect * 8 + source) == 0177777);
    }
  }
}

TEST_CASE("MicroAssembler never puts a constant where RSELECT is 37B, which would make a reference to it a refresh") {
  std::string source = EMULATOR;
  for (int constant = 0; constant < 124; constant++) {
    source += "I" + std::to_string(constant) + ": T<- " + std::to_string(constant) + ", :I0\n";
  }
  const AssembledMicrocode microcode = MicroAssembler::assemble(source);
  CHECK(MicroInstruction(microcode.word(020 + 122)).rsel() == 036);
  CHECK(refusalOf(source + "MORE: T<- 1000, :I0\n") == "line 126: no room for one more constant");
}

TEST_CASE("MicroAssembler computes constants and register numbers from others, in octal with a B and in decimal without it") {
  const AssembledMicrocode microcode = MicroAssembler::assemble(EMULATOR + ".constant START 2756B\n.constant BEFORE START - 1 - 38 // a line before\n.register X 3 + 2\nLOOP: T<- BEFORE, :NEXT\nNEXT: T<- X, :LOOP");
  CHECK(microcode.constant(MicroInstruction(microcode.word(0)).constantAddress()) == 02756 - 39);
  CHECK(MicroInstruction(microcode.word(020)).rsel() == 5);
  CHECK(refusalOf(".constant A 5\n.constant A 6") == "line 2: A has a meaning already");
  CHECK(refusalOf(".register A 5\n.register C 5") == "line 2: C would share its register with A");
  CHECK(refusalOf(".register A 40B") == "line 1: no register for A");
  CHECK(refusalOfInstruction("T<- 200000B") == "line 4: 200000B does not fit in a word");
}

TEST_CASE("MicroAssembler knows the functions of each task, and gives them to no other") {
  const auto ofTask = [](const std::string& task, const std::string& clauses) {
    const AssembledMicrocode microcode = MicroAssembler::assemble(".task EMULATOR\nLOOP: NOP, :BUS\n.task " + task + "\nBUS: " + clauses + ", :BUS");
    return MicroInstruction(microcode.word(MicroInstruction(microcode.word(0)).next()));
  };
  CHECK(ofTask("KSEC", "CLRSTAT").f1() == SpecialFunction1::TASK_SPECIFIC_14);
  CHECK(ofTask("KSEC", "KCOMM<- 60000B").f1() == SpecialFunction1::TASK_SPECIFIC_15);
  CHECK(ofTask("DWT", "DDR<- MD").f2() == SpecialFunction2::TASK_SPECIFIC_10);
  CHECK(ofTask("CURT", "XPREG<- 0").f2() == SpecialFunction2::TASK_SPECIFIC_10);
  CHECK(ofTask("CURT", "CSR<- 0").f2() == SpecialFunction2::TASK_SPECIFIC_11);
  CHECK(ofTask("DHT", "T<- SETMODE<- 38").f2() == SpecialFunction2::TASK_SPECIFIC_11);
  CHECK(refusalOf(".task CURT\nLOOP: DDR<- MD, :LOOP") == "line 2: unknown destination DDR");
  CHECK(refusalOf(".task DWT\nLOOP: CLRSTAT, :LOOP") == "line 2: unknown function CLRSTAT");
  CHECK(refusalOf(".register R 1\n.task DHT\nLOOP: SETMODE<- R, :LOOP") == "line 3: SETMODE is only for a constant, as it branches on its bit 0");
  CHECK(refusalOf(".register S 41B\n.task DWT\nLOOP: T<- S, :LOOP") == "line 3: only the emulator task has S registers and M");
}

TEST_CASE("MicroAssembler takes SETMODE for a branch when it sets the low resolution, bit 0 of its constant") {
  const std::string lowResolution = ".task DHT\nLOOP: SETMODE<- 100000B\n";
  CHECK(MicroInstruction(MicroAssembler::assemble(lowResolution + "NOP, :HIGH|LOW\nHIGH: NOP, :LOOP\nLOW: NOP, :LOOP\n").word((int) Task::DHT)).f2() == SpecialFunction2::TASK_SPECIFIC_11);
  CHECK(refusalOf(lowResolution + "NOP, :LOOP\n") == "line 2: a branch, but the next microinstruction names one target");
}

static int nextOf(const AssembledMicrocode& microcode, int address) {
  return MicroInstruction(microcode.word(address)).next();
}

TEST_CASE("MicroAssembler goes on to the next microinstruction of the source when none is named, and starts each task at its number") {
  const AssembledMicrocode microcode = MicroAssembler::assemble(".task EMULATOR\nTASK\nL<- T, :LAST\n.task MRT\nBLOCK\nLAST: T<- 0, :LAST\n");
  CHECK(MicroInstruction(microcode.word(0)).f1() == SpecialFunction1::TASK);
  CHECK(MicroInstruction(microcode.word(010)).f1() == SpecialFunction1::BLOCK);
  const int second = nextOf(microcode, 0);
  const int last   = nextOf(microcode, second);
  CHECK(second > 017);
  CHECK(MicroInstruction(microcode.word(second)).loadL());
  CHECK(last == nextOf(microcode, 010));
  CHECK(last == nextOf(microcode, last));
  CHECK(microcode.instructionCount() == 4);
}

TEST_CASE("MicroAssembler places the two targets of a branch on addresses that differ in the low bit, the one for a false condition first") {
  const std::string        branch    = ".task EMULATOR\n.register X 5\nLOOP: X<- L, SH=0\nTASK, :MORE|DONE\nDONE: L<- T, :LOOP\nMORE: T<- X, :LOOP\n";
  const AssembledMicrocode microcode = MicroAssembler::assemble(branch);
  const int                more      = nextOf(microcode, nextOf(microcode, 0));
  CHECK(more % 2 == 0);
  CHECK(MicroInstruction(microcode.word(more)).loadT());
  CHECK(MicroInstruction(microcode.word(more + 1)).loadL());
}

TEST_CASE("MicroAssembler shares the two targets among the branches that have the same") {
  const AssembledMicrocode microcode = MicroAssembler::assemble(".task EMULATOR\nA: SH=0\nL<- T, :YES|NO\nYES: ALUCY\nT<- 0, :YES|NO\nNO: L<- T, :A\n");
  const int                yes       = nextOf(microcode, nextOf(microcode, 0));
  CHECK(nextOf(microcode, nextOf(microcode, yes)) == yes);
}

TEST_CASE("MicroAssembler refuses the branches that the hardware cannot take") {
  CHECK(refusalOf(".task 0\nA: SH=0\nL<- T, :A\n") == "line 2: a branch, but the next microinstruction names one target");
  CHECK(refusalOf(".task 0\nA: L<- T\nT<- 0, :B|C\nB: TASK, :A\nC: TASK, :A\n") == "line 3: two targets, but the microinstruction before it does not branch");
  CHECK(refusalOf(".task 0\nT<- 0, :B|C\nB: TASK, :B\nC: TASK, :C\n") == "line 2: two targets, but a task starts here");
  CHECK(refusalOf(".task 0\nA: SH=0\nL<- T, :B|C\nB: SH<0\nL<- T, :D|C\nC: L<- T, :A\nD: L<- T, :A\n") == "line 5: D|C cannot be neighbours, as one of them already has another address");
  CHECK(refusalOf(".task 0\nA: SH=0\nL<- T, :B|C|D\nB: C: D: L<- T, :A\n") == "line 3: more than two targets");
}

TEST_CASE("MicroAssembler refuses to branch, or to ask for a task switch again, in the microinstruction after a TASK, as section 2.4 of the manual says") {
  CHECK(refusalOf(".task 0\nA: TASK\nSH=0\nL<- T, :A|B\nB: TASK, :A\n") == "line 2: the microinstruction after a TASK cannot branch");
  CHECK(refusalOf(".task 0\nA: TASK\nTASK, :A\n") == "line 2: the microinstruction after a TASK cannot have another");
}

TEST_CASE("MicroAssembler refuses MD in the microinstruction after MAR<-, as section 2.3 of the manual says") {
  CHECK(refusalOf(".task 0\nA: MAR<- L<- T\nL<- MD, :A\n") == "line 2: one microinstruction must come between MAR<- and MD");
  CHECK(refusalOf(".task 0\nA: MAR<- L<- T\nMD<- 0, :A\n") == "line 2: one microinstruction must come between MAR<- and MD");
}

TEST_CASE("MicroAssembler refuses microinstructions with nowhere to go, and names that are missing or repeated") {
  CHECK(refusalOf(".task 0\nA: TASK, :B\n") == "line 2: no microinstruction is B");
  CHECK(refusalOf(".task 0\nA: L<- T\nA: TASK, :A\n") == "line 3: two microinstructions are A");
  CHECK(refusalOf(".task 0\nA: L<- T\n") == "line 2: nothing comes after the last microinstruction");
  CHECK(refusalOf(".task 0\nA: L<- T\n.task 1\nB: TASK, :B\n") == "line 2: it would run into another task");
  CHECK(refusalOf(".task 0\nA: TASK, :A\n.task EMULATOR\nB: TASK, :B\n") == "line 3: task EMULATOR starts twice");
  CHECK(refusalOf(".task 20B\n") == "line 1: no task 20B");
}

TEST_CASE("MicroAssembler repeats lines, with # for the number of the copy and ## for that of the next one, 0 in the last") {
  const AssembledMicrocode microcode = MicroAssembler::assemble(".repeat 3\n.register X# 5 + #\n.end\n.task 0\n.repeat 3\nA#: T<- X#, :A##\n.end\n");
  const int                second    = nextOf(microcode, 0);
  const int                third     = nextOf(microcode, second);
  CHECK(MicroInstruction(microcode.word(0)).rsel() == 5);
  CHECK(MicroInstruction(microcode.word(second)).rsel() == 6);
  CHECK(MicroInstruction(microcode.word(third)).rsel() == 7);
  CHECK(nextOf(microcode, third) == 0);
  CHECK(refusalOf(".repeat 2\n.repeat 2\n.end\n") == "line 2: a .repeat inside another");
  CHECK(refusalOf(".repeat 2\n.task 0\n") == "line 1: a .repeat without its .end");
  CHECK(refusalOf(".end\n") == "line 1: an .end without its .repeat");
  CHECK(refusalOf(".repeat X\n.end\n") == "line 1: .repeat takes a number of copies");
}

TEST_CASE("MicroAssembler refuses more microinstructions than the ROM has") {
  CHECK(refusalOf(".task 0\nA: T<- 0\n.repeat 1023\nT<- 0\n.end\nT<- 0, :A\n").find("the ROM has no room") != std::string::npos);
}
