#ifndef ControlMemoryConfigurationSpy_hpp
#define ControlMemoryConfigurationSpy_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstructionBank.hpp"


class ControlMemoryConfigurationSpy : public ControlMemoryConfiguration {
private:
  mutable int _bankselDecodings;

public:
  ControlMemoryConfigurationSpy() :
  _bankselDecodings(0)
  {
  }

  int bankselDecodings() const {
    return _bankselDecodings;
  }

  MicroInstructionBank switchMode(MicroInstructionBank bank, int next) const override {
    return bank;
  }

  int banksel(unsigned short aluOutput) const override {
    _bankselDecodings++;
    return 0;
  }

  int sRegisterBank(unsigned short bus) const override {
    return 0;
  }
};


#endif
