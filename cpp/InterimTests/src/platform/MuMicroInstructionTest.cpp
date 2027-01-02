#include "doctest.h"

#include "cpu/MicroInstruction.hpp"
#include "microassembler/mu/MuMicroInstruction.hpp"
#include "microassembler/mu/MuText.hpp"
#include "platform/MuDefinitions.hpp"

#include <stdexcept>
#include <string>


static const int NEXT = 0123;

static MuSymbols definitions() {
  const MuText text("", MuDefinitions::text());
  MuSymbols    symbols;
  for (const MuStatement& statement : text.statements()) {
    symbols.define(statement.text());
  }
  return symbols;
}

static const MuSymbols* symbols() {
  static const MuSymbols SYMBOLS = definitions();
  return &SYMBOLS;
}

static MicroInstruction instructionOf(const std::string& clauses) {
  return MicroInstruction(MuMicroInstruction(clauses, symbols()).draft().word(NEXT));
}

static std::string refusalOf(const std::string& clauses) {
  try {
    instructionOf(clauses);
  }
  catch (const std::invalid_argument& refusal) {
    return refusal.what();
  }
  return "assembled";
}

static int constantOf(const MicroInstruction& instruction) {
  return symbols()->constants().memory()[(size_t) instruction.constantAddress()];
}

TEST_CASE("MuMicroInstruction puts an operand on the bus and a function of it and T in the ALU, for every destination of the clause") {
  const MicroInstruction instruction = instructionOf("MAR_L_X+T");
  CHECK(instruction.rsel() == 5);
  CHECK(instruction.bs() == BusSource::READ_R);
  CHECK(instruction.aluf() == ALUFunction::BUS_PLUS_T);
  CHECK(instruction.f1() == SpecialFunction1::LOAD_MAR);
  CHECK(instruction.f2() == SpecialFunction2::NONE);
  CHECK(instruction.loadL());
  CHECK(!instruction.loadT());
  CHECK(instruction.next() == NEXT);
  CHECK(instructionOf("L_X+T+1").aluf() == ALUFunction::BUS_PLUS_T_PLUS_1);
  CHECK(instructionOf("L_XANDNOTT").aluf() == ALUFunction::BUS_AND_NOT_T);
}

TEST_CASE("MuMicroInstruction passes the bus through the ALU when a destination takes the ALU and the source is only on the bus") {
  CHECK(instructionOf("L_MD").aluf() == ALUFunction::BUS);
  CHECK(instructionOf("L_MD").bs() == BusSource::READ_MD);
  CHECK(instructionOf("L_T").aluf() == ALUFunction::T);
  CHECK(instructionOf("T_MD").loadT());
}

TEST_CASE("MuMicroInstruction uses a bus source for two clauses, as the manual's L_MD-T, T_MD") {
  const MicroInstruction instruction = instructionOf("L_MD-T,T_MD");
  CHECK(instruction.bs() == BusSource::READ_MD);
  CHECK(instruction.aluf() == ALUFunction::BUS_MINUS_T);
  CHECK(instruction.loadL());
  CHECK(instruction.loadT());
  CHECK(refusalOf("L_MD,T_X") == "the microinstruction uses BS twice");
  CHECK(refusalOf("T_X,MD_Y") == "the microinstruction uses RSELECT twice");
  CHECK(refusalOf("MAR_X,TASK") == "the microinstruction uses F1 twice");
  CHECK(refusalOf("L_X+T,MAR_X") == "the microinstruction uses ALUF twice");
}

TEST_CASE("MuMicroInstruction loads an R register from L, maybe shifted, and an S register only from L itself") {
  const MicroInstruction shifted = instructionOf("X_LLSH1");
  CHECK(shifted.bs() == BusSource::LOAD_R);
  CHECK(shifted.rsel() == 5);
  CHECK(shifted.f1() == SpecialFunction1::L_LSH_1);
  const MicroInstruction magic = instructionOf("X_LMRSH1");
  CHECK(magic.f1() == SpecialFunction1::L_RSH_1);
  CHECK(magic.f2() == SpecialFunction2::TASK_SPECIFIC_11);
  CHECK(instructionOf("S_L").bs() == BusSource::TASK_SPECIFIC_4);
  CHECK(instructionOf("S_L").rsel() == 1);
  CHECK(instructionOf("T_S").bs() == BusSource::TASK_SPECIFIC_3);
  CHECK(instructionOf("MD_M").rsel() == 0);
  CHECK(refusalOf("S_LLSH1") == "an S register is not loaded from the shifter");
  CHECK(refusalOf("X_T") == "X cannot take T");
}

TEST_CASE("MuMicroInstruction reads a constant with F1, or with F2 when F1 is used") {
  const MicroInstruction first = instructionOf("T_5");
  CHECK(first.f1() == SpecialFunction1::CONSTANT);
  CHECK(constantOf(first) == 5);
  const MicroInstruction second = instructionOf("L_5+T,TASK");
  CHECK(second.f1() == SpecialFunction1::TASK);
  CHECK(second.f2() == SpecialFunction2::CONSTANT);
  CHECK(constantOf(second) == 5);
}

TEST_CASE("MuMicroInstruction reads the constant 0 only when no clause makes the bus 0 by loading an R register") {
  CHECK(instructionOf("L_0").f1() == SpecialFunction1::CONSTANT);
  CHECK(constantOf(instructionOf("L_0")) == 0);
  const MicroInstruction free = instructionOf("T_0,X_L");
  CHECK(free.f1() == SpecialFunction1::NONE);
  CHECK(free.bs() == BusSource::LOAD_R);
  CHECK(free.rsel() == 5);
  CHECK(free.loadT());
}

TEST_CASE("MuMicroInstruction puts a mask constant on the bus beside its bus source, with neither F1 nor F2") {
  const MicroInstruction instruction = instructionOf("SINK_M7,L_DISP+T,TASK");
  CHECK(instruction.bs() == BusSource::READ_DISP);
  CHECK(instruction.f1() == SpecialFunction1::TASK);
  CHECK(instruction.f2() == SpecialFunction2::NONE);
  CHECK(constantOf(instruction) == 7);
}

TEST_CASE("MuMicroInstruction makes the sources and destinations that are a function drive the bus as their type says") {
  CHECK(instructionOf("DNS_LLSH1").bs() == BusSource::LOAD_R);
  CHECK(instructionOf("DNS_LLSH1").f2() == SpecialFunction2::TASK_SPECIFIC_12);
  CHECK(instructionOf("L_ACDEST").bs() == BusSource::READ_R);
  CHECK(instructionOf("L_ACDEST").f2() == SpecialFunction2::TASK_SPECIFIC_13);
  CHECK(instructionOf("L_RSNF").bs() == BusSource::NONE);
  CHECK(instructionOf("L_RSNF").f1() == SpecialFunction1::TASK_SPECIFIC_16);
  CHECK(instructionOf("L_DATA").bs() == BusSource::NONE);
  CHECK(instructionOf("L_DATA").f2() == SpecialFunction2::TASK_SPECIFIC_10);
  CHECK(instructionOf("XMAR_X").f1() == SpecialFunction1::LOAD_MAR);
  CHECK(instructionOf("XMAR_X").f2() == SpecialFunction2::LOAD_MD);
}

TEST_CASE("MuMicroInstruction performs functions, and gives R0 to the bus when no clause names a source, as Mu does") {
  const MicroInstruction instruction = instructionOf("SH=0,TASK,NOP");
  CHECK(instruction.f1() == SpecialFunction1::TASK);
  CHECK(instruction.f2() == SpecialFunction2::SH_EQUALS_ZERO);
  CHECK(instruction.bs() == BusSource::READ_R);
  CHECK(instruction.rsel() == 0);
  CHECK(MuMicroInstruction("TASK,:LOOP", symbols()).target() == "LOOP");
  CHECK(MuMicroInstruction("TASK", symbols()).target().empty());
}

TEST_CASE("MuMicroInstruction refuses what it does not know and what the hardware cannot do") {
  CHECK(refusalOf("JUMP") == "unknown function JUMP");
  CHECK(refusalOf("MD") == "unknown function MD");
  CHECK(refusalOf("5_L") == "unknown destination 5");
  CHECK(refusalOf("L_Z") == "L cannot take Z");
  CHECK(refusalOf("L_T+5") == "L cannot take T+5");
  CHECK(refusalOf("X_Y+T") == "X cannot take Y+T");
  CHECK(refusalOf("MD_T") == "MD cannot take T");
}
