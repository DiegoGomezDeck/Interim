#ifndef OrbitFunctions_hpp
#define OrbitFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "orbit/OrbitController.hpp"


class OrbitFunctions : public TaskSpecificFunctions {
private:
  static const unsigned short   ALL_ONES     = 0177777;
  static const int              NONE         = 0;
  static const int              NEXT_7       = 4;
  static const SpecialFunction2 UNDECODED_F2 = SpecialFunction2::TASK_SPECIFIC_17;

  OrbitController* const _orbit;

public:
  static const SpecialFunction1 ORBITDWC       = SpecialFunction1::TASK_SPECIFIC_14;
  static const SpecialFunction1 ORBITDBCWID    = SpecialFunction1::TASK_SPECIFIC_15;
  static const SpecialFunction1 ORBITDATA      = SpecialFunction1::TASK_SPECIFIC_16;
  static const SpecialFunction1 ORBITSTATUS    = SpecialFunction1::TASK_SPECIFIC_17;
  static const SpecialFunction2 ORBITDBCWIDSET = SpecialFunction2::TASK_SPECIFIC_10;
  static const SpecialFunction2 ORBITXY        = SpecialFunction2::TASK_SPECIFIC_11;
  static const SpecialFunction2 ORBITHEIGHT    = SpecialFunction2::TASK_SPECIFIC_12;
  static const SpecialFunction2 ORBITFONT      = SpecialFunction2::TASK_SPECIFIC_13;
  static const SpecialFunction2 ORBITINK       = SpecialFunction2::TASK_SPECIFIC_14;
  static const SpecialFunction2 ORBITCONTROL   = SpecialFunction2::TASK_SPECIFIC_15;
  static const SpecialFunction2 ORBITROSCMD    = SpecialFunction2::TASK_SPECIFIC_16;

  explicit OrbitFunctions(OrbitController* orbit);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short busAND(const MicroInstruction& instruction);

  int executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void block();

  void switchedTo();

  void executing();

};


#endif
