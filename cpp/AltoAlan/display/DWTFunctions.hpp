#ifndef DWTFunctions_hpp
#define DWTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "display/DisplayController.hpp"
#include "display/DisplayTaskFunctions.hpp"


class DWTFunctions : public DisplayTaskFunctions {
protected:
  bool definesF2(SpecialFunction2 f2) const;

public:
  static const SpecialFunction2 LOAD_DDR = SpecialFunction2::TASK_SPECIFIC_10;

  explicit DWTFunctions(DisplayController* controller);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  void block();

};


#endif
