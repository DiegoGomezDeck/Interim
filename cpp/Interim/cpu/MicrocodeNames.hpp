#ifndef MicrocodeNames_hpp
#define MicrocodeNames_hpp

#include "cpu/BusSource.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "microcode/Task.hpp"

#include <string>


class MicrocodeNames {
private:
  static bool isDisk(Task task);

  static std::string emulatorBS(BusSource bs);

  static std::string diskBS(BusSource bs);

  static std::string etherBS(BusSource bs);

  static std::string emulatorF1(SpecialFunction1 f1);

  static std::string diskF1(SpecialFunction1 f1);

  static std::string etherF1(SpecialFunction1 f1);

  static std::string emulatorF2(SpecialFunction2 f2);

  static std::string diskF2(SpecialFunction2 f2);

  static std::string etherF2(SpecialFunction2 f2);

  static std::string dwtF2(SpecialFunction2 f2);

  static std::string curtF2(SpecialFunction2 f2);

  static std::string dhtF2(SpecialFunction2 f2);

  static std::string dvtF2(SpecialFunction2 f2);

  static std::string tridentF2(SpecialFunction2 f2);

public:
  static std::string task(Task task);

  static std::string location(Task task, int mpc);

  static std::string bs(Task task, BusSource bs);

  static std::string f1(Task task, SpecialFunction1 f1);

  static std::string f2(Task task, SpecialFunction2 f2);

  static bool isTrident(Task task);

};


#endif
