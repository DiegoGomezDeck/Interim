#ifndef ALU_hpp
#define ALU_hpp

#include "cpu/ALUFunction.hpp"
#include "cpu/ALUOutput.hpp"


class ALU {
private:
  static const unsigned short ZERO = 0;

  ALUOutput logic(int word) const;

  ALUOutput plus(unsigned short a, unsigned short b, bool carryIn) const;

  ALUOutput minus(unsigned short a, unsigned short b, bool carryIn) const;

public:
  ALUOutput execute(ALUFunction aluf, unsigned short bus, unsigned short t, bool skip) const;

};


#endif
