#ifndef MicroInstruction_hpp
#define MicroInstruction_hpp

#include "cpu/ALUFunction.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/MicroInstructionField.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "memory/MemoryOperation.hpp"


class MicroInstruction {
private:
  static const unsigned int F1_HIGH_ORDER_BIT = 0x00080000u;
  static const unsigned int F2_HIGH_ORDER_BIT = 0x00008000u;
  static const unsigned int LOAD_L_BIT        = 0x00000400u;

public:
  static const unsigned int INVERTED_BITS = F1_HIGH_ORDER_BIT | F2_HIGH_ORDER_BIT | LOAD_L_BIT;

private:
  static const int                   BS_WIDTH               = 3;
  static const int                   R37                    = 037;
  static const SpecialFunction1      FIRST_TASK_SPECIFIC_F1 = SpecialFunction1::TASK_SPECIFIC_10;
  static const SpecialFunction2      FIRST_TASK_SPECIFIC_F2 = SpecialFunction2::TASK_SPECIFIC_10;
  static const MicroInstructionField RSEL;
  static const MicroInstructionField ALUF;
  static const MicroInstructionField BS;
  static const MicroInstructionField F1;
  static const MicroInstructionField F2;
  static const MicroInstructionField LOAD_T;
  static const MicroInstructionField LOAD_L;
  static const MicroInstructionField NEXT;

  const unsigned int     _word;
  const int              _rsel;
  const ALUFunction      _aluf;
  const BusSource        _bs;
  const SpecialFunction1 _f1;
  const SpecialFunction2 _f2;
  const bool             _loadT;
  const bool             _loadL;
  const int              _next;
  const MemoryOperation  _memoryOperation;

  static bool decodesConstant(SpecialFunction1 f1, SpecialFunction2 f2);

  static MemoryOperation memoryOperationOf(SpecialFunction1 f1, SpecialFunction2 f2, BusSource bs);

public:
  explicit MicroInstruction(unsigned int word);

  unsigned int word() const;

  int rsel() const;

  ALUFunction aluf() const;

  BusSource bs() const;

  SpecialFunction1 f1() const;

  SpecialFunction2 f2() const;

  bool loadT() const;

  bool loadL() const;

  int next() const;

  bool hasTaskSpecificF1() const;

  bool hasTaskSpecificF2() const;

  bool readsConstant() const;

  bool hasTaskSpecificBS() const;

  bool concernsItsTask() const;

  bool loadsR() const;

  bool readsMD() const;

  bool loadsMD() const;

  bool startsReference() const;

  bool startsExtendedReference() const;

  bool startsRefresh() const;

  MemoryOperation memoryOperation() const;

  bool switchesTask() const;

  bool loadTFromALU() const;

  int constantAddress() const;

  MicroInstruction bsAlone() const;

  MicroInstruction f1Alone() const;

  MicroInstruction f2Alone() const;

};


#endif
