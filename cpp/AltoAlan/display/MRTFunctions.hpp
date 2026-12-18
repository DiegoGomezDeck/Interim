#ifndef MRTFunctions_hpp
#define MRTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "display/DisplayController.hpp"
#include "display/DisplayTaskFunctions.hpp"


class MRTFunctions : public DisplayTaskFunctions {
protected:
  bool definesF2(SpecialFunction2 f2) const;

public:
  explicit MRTFunctions(DisplayController* controller);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

};


#endif
