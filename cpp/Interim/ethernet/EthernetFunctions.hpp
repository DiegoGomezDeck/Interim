#ifndef EthernetFunctions_hpp
#define EthernetFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "ethernet/EthernetController.hpp"


class EthernetFunctions : public TaskSpecificFunctions {
private:
  static const unsigned short   ALL_ONES     = 0177777;
  static const int              NONE         = 0;
  static const int              NEXT_7       = 4;
  static const int              NEXT_6       = 010;
  static const int              IOCMD_SHIFT  = 2;
  static const SpecialFunction2 UNDECODED_F2 = SpecialFunction2::TASK_SPECIFIC_17;

  EthernetController* const _controller;

  int ebfct() const;

public:
  static const BusSource        EIDFCT = BusSource::TASK_SPECIFIC_4;
  static const SpecialFunction1 EILFCT = SpecialFunction1::TASK_SPECIFIC_13;
  static const SpecialFunction1 EPFCT  = SpecialFunction1::TASK_SPECIFIC_14;
  static const SpecialFunction1 EWFCT  = SpecialFunction1::TASK_SPECIFIC_15;
  static const SpecialFunction2 EODFCT = SpecialFunction2::TASK_SPECIFIC_10;
  static const SpecialFunction2 EOSFCT = SpecialFunction2::TASK_SPECIFIC_11;
  static const SpecialFunction2 ERBFCT = SpecialFunction2::TASK_SPECIFIC_12;
  static const SpecialFunction2 EEFCT  = SpecialFunction2::TASK_SPECIFIC_13;
  static const SpecialFunction2 EBFCT  = SpecialFunction2::TASK_SPECIFIC_14;
  static const SpecialFunction2 ECBFCT = SpecialFunction2::TASK_SPECIFIC_15;
  static const SpecialFunction2 EISFCT = SpecialFunction2::TASK_SPECIFIC_16;

  explicit EthernetFunctions(EthernetController* controller);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short f1BusSource(const MicroInstruction& instruction) const;

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void block();

  void switchedTo();

  void executing();

};


#endif
