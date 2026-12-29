#ifndef ALU_hpp
#define ALU_hpp

#include "cpu/ALUFunction.hpp"
#include "cpu/ALUOutput.hpp"


class ALU {
private:
  static const unsigned short ZERO = 0;

  void logic(int word, ALUOutput* output) const;

  void plus(unsigned short a, unsigned short b, bool carryIn, ALUOutput* output) const;

  void minus(unsigned short a, unsigned short b, bool carryIn, ALUOutput* output) const;

public:
  void execute(ALUFunction aluf, unsigned short bus, unsigned short t, bool skip, ALUOutput* output) const;

};


#endif
