#ifndef TaskSpecificFunctionsSpy_hpp
#define TaskSpecificFunctionsSpy_hpp

#include "cpu/BusSource.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/TaskSpecificFunctions.hpp"


class TaskSpecificFunctionsSpy : public TaskSpecificFunctions {
private:
  unsigned short   _busSource;
  unsigned short   _busAND;
  SpecialFunction1 _f1;
  unsigned short   _f1Bus;
  int              _f1Modifier;
  int              _blocks;
  int              _switches;
  int              _executions;
  mutable int      _questions;

public:
  explicit TaskSpecificFunctionsSpy(unsigned short busSource) :
  _busSource(busSource),
  _busAND(0177777),
  _f1(SpecialFunction1::NONE),
  _f1Bus(0),
  _f1Modifier(0),
  _blocks(0),
  _switches(0),
  _executions(0),
  _questions(0)
  {
  }

  int questions() const {
    return _questions;
  }

  int switches() const {
    return _switches;
  }

  void switchedTo() override {
    _switches++;
  }

  int executions() const {
    return _executions;
  }

  void executing() override {
    _executions++;
  }

  int blocks() const {
    return _blocks;
  }

  void block() override {
    _blocks++;
  }

  SpecialFunction1 f1() const {
    return _f1;
  }

  unsigned short f1Bus() const {
    return _f1Bus;
  }

  void answerF1(int modifier) {
    _f1Modifier = modifier;
  }

  void andOntoTheBus(unsigned short word) {
    _busAND = word;
  }

  unsigned short busAND(const MicroInstruction& instruction) override {
    _questions++;
    return _busAND;
  }

  int executeF1(SpecialFunction1 f1, unsigned short bus) override {
    _f1    = f1;
    _f1Bus = bus;
    return _f1Modifier;
  }

  bool isEmulated(const MicroInstruction& instruction) const override {
    _questions++;
    return true;
  }

  int rsel(const MicroInstruction& instruction, const Registers& registers) const override {
    _questions++;
    return instruction.rsel();
  }

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) override {
    return _busSource;
  }

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) override {
    return 0;
  }

  bool replacesLoadR(const MicroInstruction& instruction) const override {
    _questions++;
    return false;
  }
};


#endif
