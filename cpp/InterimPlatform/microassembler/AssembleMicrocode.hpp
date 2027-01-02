#ifndef AssembleMicrocode_hpp
#define AssembleMicrocode_hpp

#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/MicroBinary.hpp"

#include <ostream>
#include <string>
#include <vector>


class AssembleMicrocode {
private:
  static const int SUCCESS = 0;
  static const int FAILURE = 1;

  static void write(const AssembledPROMs& proms, const std::string& folder);

  static void write(const MicroBinary& binary, const std::string& path);

public:
  static int run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err);

};


#endif
