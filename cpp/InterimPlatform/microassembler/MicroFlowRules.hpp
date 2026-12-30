#ifndef MicroFlowRules_hpp
#define MicroFlowRules_hpp

#include "microassembler/Microprogram.hpp"

#include <string>


class MicroFlowRules {
private:
  static void check(const MicroStep& step, const MicroStep& next);

  static void require(bool condition, const MicroStep& step, const std::string& reason);

public:
  static void check(const Microprogram& program);

};


#endif
