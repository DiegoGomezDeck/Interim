#ifndef MuAssembler_hpp
#define MuAssembler_hpp

#include "microassembler/AssembledMicrocode.hpp"
#include "microassembler/mu/MuProgram.hpp"

#include <string>


class MuAssembler {
public:
  static MuProgram read(const std::string& path);

  static AssembledMicrocode assemble(const std::string& path);

};


#endif
