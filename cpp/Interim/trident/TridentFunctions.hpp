#ifndef TridentFunctions_hpp
#define TridentFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "trident/TridentController.hpp"


class TridentFunctions : public TaskSpecificFunctions {
private:
  static const unsigned short ALL_ONES = 0177777;
  static const int            NONE     = 0;

  bool isEmulated(SpecialFunction1 f1) const;

  bool isEmulated(SpecialFunction2 f2) const;

protected:
  TridentController* const _controller;

public:
  static const SpecialFunction2 STATUS  = SpecialFunction2::TASK_SPECIFIC_10;
  static const SpecialFunction2 KTAG    = SpecialFunction2::TASK_SPECIFIC_12;
  static const SpecialFunction2 KDTA    = SpecialFunction2::TASK_SPECIFIC_13;
  static const SpecialFunction2 WAIT    = SpecialFunction2::TASK_SPECIFIC_14;
  static const SpecialFunction2 WAIT_15 = SpecialFunction2::TASK_SPECIFIC_15;
  static const SpecialFunction2 RESET   = SpecialFunction2::TASK_SPECIFIC_16;
  static const SpecialFunction2 EMPTY   = SpecialFunction2::TASK_SPECIFIC_17;

  explicit TridentFunctions(TridentController* controller);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short busAND(const MicroInstruction& instruction);

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void switchedTo();

  void executing();

};


#endif
