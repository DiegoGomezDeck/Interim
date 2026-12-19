#ifndef DiskFunctions_hpp
#define DiskFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "disk/DiskController.hpp"


class DiskFunctions : public TaskSpecificFunctions {
private:
  static const SpecialFunction1 UNDEFINED_F1 = SpecialFunction1::TASK_SPECIFIC_10;
  static const SpecialFunction2 UNDEFINED_F2 = SpecialFunction2::TASK_SPECIFIC_17;
  static const unsigned short   ALL_ONES     = 0177777;
  static const int              NONE         = 0;
  static const int              ONE          = 1;

  int condition(bool flag) const;

  int diskCondition(SpecialFunction2 f2) const;

protected:
  DiskController* const _controller;

  virtual int initModifier() const = 0;

public:
  static const SpecialFunction1 STROBE     = SpecialFunction1::TASK_SPECIFIC_11;
  static const SpecialFunction1 LOAD_KSTAT = SpecialFunction1::TASK_SPECIFIC_12;
  static const SpecialFunction1 INCRECNO   = SpecialFunction1::TASK_SPECIFIC_13;
  static const SpecialFunction1 CLRSTAT    = SpecialFunction1::TASK_SPECIFIC_14;
  static const SpecialFunction1 LOAD_KCOMM = SpecialFunction1::TASK_SPECIFIC_15;
  static const SpecialFunction1 LOAD_KADR  = SpecialFunction1::TASK_SPECIFIC_16;
  static const SpecialFunction1 LOAD_KDATA = SpecialFunction1::TASK_SPECIFIC_17;
  static const SpecialFunction2 INIT       = SpecialFunction2::TASK_SPECIFIC_10;
  static const SpecialFunction2 RWC        = SpecialFunction2::TASK_SPECIFIC_11;
  static const SpecialFunction2 RECNO      = SpecialFunction2::TASK_SPECIFIC_12;
  static const SpecialFunction2 XFRDAT     = SpecialFunction2::TASK_SPECIFIC_13;
  static const SpecialFunction2 SWRNRDY    = SpecialFunction2::TASK_SPECIFIC_14;
  static const SpecialFunction2 NFER       = SpecialFunction2::TASK_SPECIFIC_15;
  static const SpecialFunction2 STROBON    = SpecialFunction2::TASK_SPECIFIC_16;
  static const BusSource        READ_KSTAT = BusSource::TASK_SPECIFIC_3;
  static const BusSource        READ_KDATA = BusSource::TASK_SPECIFIC_4;

  explicit DiskFunctions(DiskController* controller);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short f1BusSource(const MicroInstruction& instruction) const;

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  void executing();

  bool replacesLoadR(const MicroInstruction& instruction) const;

};


#endif
