#ifndef TaskSpecificFunctions_hpp
#define TaskSpecificFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"


class TaskSpecificFunctions {
public:
  virtual ~TaskSpecificFunctions() {
  }

  virtual bool isEmulated(const MicroInstruction& instruction) const = 0;

  virtual int rsel(const MicroInstruction& instruction, const Registers& registers) const = 0;

  virtual unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) = 0;

  virtual unsigned short f1BusSource(const MicroInstruction& instruction) const = 0;

  virtual void executeF1(SpecialFunction1 f1, unsigned short bus) = 0;

  virtual int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) = 0;

  virtual bool replacesLoadR(const MicroInstruction& instruction) const = 0;

  virtual void block() = 0;

  virtual void switchedTo() = 0;

  virtual void executing() = 0;

};


#endif
