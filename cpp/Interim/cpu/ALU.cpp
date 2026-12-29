#include "ALU.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


void ALU::execute(ALUFunction aluf, unsigned short bus, unsigned short t, bool skip, ALUOutput* output) const {
  switch (aluf) {
    case ALUFunction::BUS:
    case ALUFunction::UNDEFINED_16:
    case ALUFunction::UNDEFINED_17:
      logic(bus, output);
      break;
    case ALUFunction::T:
      logic(t, output);
      break;
    case ALUFunction::BUS_OR_T:
      logic(bus | t, output);
      break;
    case ALUFunction::BUS_AND_T:
    case ALUFunction::BUS_DOT_T:
      logic(bus & t, output);
      break;
    case ALUFunction::BUS_XOR_T:
      logic(bus ^ t, output);
      break;
    case ALUFunction::BUS_PLUS_1:
      plus(bus, ZERO, true, output);
      break;
    case ALUFunction::BUS_MINUS_1:
      minus(bus, ZERO, false, output);
      break;
    case ALUFunction::BUS_PLUS_T:
      plus(bus, t, false, output);
      break;
    case ALUFunction::BUS_MINUS_T:
      minus(bus, t, true, output);
      break;
    case ALUFunction::BUS_MINUS_T_MINUS_1:
      minus(bus, t, false, output);
      break;
    case ALUFunction::BUS_PLUS_T_PLUS_1:
      plus(bus, t, true, output);
      break;
    case ALUFunction::BUS_PLUS_SKIP:
      plus(bus, ZERO, skip, output);
      break;
    case ALUFunction::BUS_AND_NOT_T:
      logic(bus & ~t, output);
      break;
    default:
      throw std::logic_error("undefined ALU function");
  }
}

void ALU::logic(int word, ALUOutput* output) const {
  output->hold(Word16::fromInt(word), false);
}

void ALU::plus(unsigned short a, unsigned short b, bool carryIn, ALUOutput* output) const {
  output->hold(Word16::addWithCarry(a, b, carryIn), Word16::carryOfAddWithCarry(a, b, carryIn));
}

void ALU::minus(unsigned short a, unsigned short b, bool carryIn, ALUOutput* output) const {
  plus(a, Word16::complement(b), carryIn, output);
}
