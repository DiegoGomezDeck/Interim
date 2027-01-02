#ifndef AssembleMicrocode_hpp
#define AssembleMicrocode_hpp

#include "microassembler/AssembledMicrocode.hpp"

#include <ostream>
#include <string>
#include <vector>


class AssembleMicrocode {
private:
  static const int SUCCESS = 0;
  static const int FAILURE = 1;

  static void write(const AssembledMicrocode& microcode, const std::string& folder, std::ostream& out);

public:
  static int run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err);

};


#endif
