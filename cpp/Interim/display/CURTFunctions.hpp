#ifndef CURTFunctions_hpp
#define CURTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "display/DisplayController.hpp"
#include "display/DisplayTaskFunctions.hpp"


class CURTFunctions : public DisplayTaskFunctions {
protected:
  bool definesF2(SpecialFunction2 f2) const;

public:
  static const SpecialFunction2 LOAD_XPREG = SpecialFunction2::TASK_SPECIFIC_10;
  static const SpecialFunction2 LOAD_CSR   = SpecialFunction2::TASK_SPECIFIC_11;

  explicit CURTFunctions(DisplayController* controller);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  void block();

  void switchedTo();

};


#endif
