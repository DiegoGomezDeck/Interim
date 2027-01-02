#ifndef MuAssembler_hpp
#define MuAssembler_hpp

#include "microassembler/AssembledMicrocode.hpp"

#include <string>


class MuAssembler {
public:
  static AssembledMicrocode assemble(const std::string& path);

};


#endif
