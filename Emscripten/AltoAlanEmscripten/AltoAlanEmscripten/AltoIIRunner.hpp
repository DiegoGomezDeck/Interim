#ifndef AltoIIRunner_hpp
#define AltoIIRunner_hpp

#include "system/AltoII.hpp"

#include <string>


class AltoIIRunner {
public:
  static constexpr int CYCLES_PER_FRAME = 98039;

private:
  AltoII* const _alto;
  long long     _cycles;
  bool          _halted;
  std::string   _haltReason;

  void cycleTheAlto(int cycles);

public:
  explicit AltoIIRunner(AltoII* alto);

  void runFrame();

  void run(int cycles);

  long long cycles() const;

  bool isHalted() const;

  const std::string& haltReason() const;

};


#endif
