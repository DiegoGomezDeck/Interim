#ifndef MicrocodeNames_hpp
#define MicrocodeNames_hpp

#include "cpu/SpecialFunction1.hpp"
#include "cpu/Task.hpp"

#include <string>


class MicrocodeNames {
private:
  static bool isDisk(Task task);

  static std::string emulatorF1(SpecialFunction1 f1);

  static std::string diskF1(SpecialFunction1 f1);

  static std::string etherF1(SpecialFunction1 f1);

public:
  static std::string task(Task task);

  static std::string f1(Task task, SpecialFunction1 f1);

};


#endif
