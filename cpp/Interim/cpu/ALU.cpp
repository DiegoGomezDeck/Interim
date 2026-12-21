#include "ALU.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


bool ALU::defines(ALUFunction aluf) const {
  return aluf != ALUFunction::UNDEFINED_16 && aluf != ALUFunction::UNDEFINED_17;
}

ALUOutput ALU::execute(ALUFunction aluf, unsigned short bus, unsigned short t, bool skip) const {
  switch (aluf) {
    case ALUFunction::BUS:
    case ALUFunction::UNDEFINED_16:
    case ALUFunction::UNDEFINED_17:
      return logic(bus);
    case ALUFunction::T:
      return logic(t);
    case ALUFunction::BUS_OR_T:
      return logic(bus | t);
    case ALUFunction::BUS_AND_T:
    case ALUFunction::BUS_DOT_T:
      return logic(bus & t);
    case ALUFunction::BUS_XOR_T:
      return logic(bus ^ t);
    case ALUFunction::BUS_PLUS_1:
      return plus(bus, ZERO, true);
    case ALUFunction::BUS_MINUS_1:
      return minus(bus, ZERO, false);
    case ALUFunction::BUS_PLUS_T:
      return plus(bus, t, false);
    case ALUFunction::BUS_MINUS_T:
      return minus(bus, t, true);
    case ALUFunction::BUS_MINUS_T_MINUS_1:
      return minus(bus, t, false);
    case ALUFunction::BUS_PLUS_T_PLUS_1:
      return plus(bus, t, true);
    case ALUFunction::BUS_PLUS_SKIP:
      return plus(bus, ZERO, skip);
    case ALUFunction::BUS_AND_NOT_T:
      return logic(bus & ~t);
    default:
      throw std::logic_error("undefined ALU function");
  }
}

ALUOutput ALU::logic(int word) const {
  return ALUOutput(Word16::fromInt(word), false);
}

ALUOutput ALU::plus(unsigned short a, unsigned short b, bool carryIn) const {
  return ALUOutput(Word16::addWithCarry(a, b, carryIn), Word16::carryOfAddWithCarry(a, b, carryIn));
}

ALUOutput ALU::minus(unsigned short a, unsigned short b, bool carryIn) const {
  return plus(a, Word16::complement(b), carryIn);
}
