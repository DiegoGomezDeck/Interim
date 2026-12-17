#include "MicroInstruction.hpp"


const BitField MicroInstruction::RSEL   = BitField(27,  5);
const BitField MicroInstruction::ALUF   = BitField(23,  4);
const BitField MicroInstruction::BS     = BitField(20,  3);
const BitField MicroInstruction::F1     = BitField(16,  4);
const BitField MicroInstruction::F2     = BitField(12,  4);
const BitField MicroInstruction::LOAD_T = BitField(11,  1);
const BitField MicroInstruction::LOAD_L = BitField(10,  1);
const BitField MicroInstruction::NEXT   = BitField( 0, 10);

MicroInstruction::MicroInstruction(unsigned int word) :
  _word(word)
{
}

int MicroInstruction::rsel() const {
  return RSEL.extractFrom(_word);
}

int MicroInstruction::aluFunction() const {
  return ALUF.extractFrom(_word);
}

int MicroInstruction::busSource() const {
  return BS.extractFrom(_word);
}

int MicroInstruction::f1() const {
  return F1.extractFrom(_word);
}

int MicroInstruction::f2() const {
  return F2.extractFrom(_word);
}

bool MicroInstruction::loadsT() const {
  return LOAD_T.isSetIn(_word);
}

bool MicroInstruction::loadsL() const {
  return LOAD_L.isSetIn(_word);
}

int MicroInstruction::next() const {
  return NEXT.extractFrom(_word);
}
