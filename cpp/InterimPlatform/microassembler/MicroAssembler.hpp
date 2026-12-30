#ifndef MicroAssembler_hpp
#define MicroAssembler_hpp

#include "microassembler/AssembledMicrocode.hpp"
#include "microassembler/Microprogram.hpp"
#include "microassembler/SourceLine.hpp"

#include <string>
#include <vector>


class MicroAssembler {
private:
  static const int WORDS = 1024;

  static std::vector<SourceLine> linesOf(const std::string& source);

  static std::vector<unsigned int> wordsOf(const Microprogram& program);

public:
  static AssembledMicrocode assemble(const std::string& source);

};


#endif
