#ifndef UnemulatedFunctions_hpp
#define UnemulatedFunctions_hpp

#include "cpu/TaskSpecificFunctions.hpp"


class UnemulatedFunctions : public TaskSpecificFunctions {
private:
  static const unsigned short ALL_ONES = 0177777;

public:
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
