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
  static const unsigned short ALL_ONES = 0177777;
  static const int            NONE     = 0;
  static const int            NEXT_7   = 4;

  OrbitController* const _orbit;

public:
  static const SpecialFunction1 ORBITSTATUS = SpecialFunction1::TASK_SPECIFIC_17;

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
