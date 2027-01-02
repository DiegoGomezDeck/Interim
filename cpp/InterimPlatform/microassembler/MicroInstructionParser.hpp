#ifndef MicroInstructionParser_hpp
#define MicroInstructionParser_hpp

#include "cpu/ALUFunction.hpp"
#include "microassembler/ConstantLayout.hpp"
#include "microassembler/MicroInstructionDraft.hpp"
#include "microassembler/MicroSymbols.hpp"
#include "microcode/Task.hpp"

#include <string>
#include <vector>


class MicroInstructionParser {
private:
  const MicroSymbols* const _symbols;
  ConstantLayout* const     _constants;
  const Task                _task;
  MicroInstructionDraft     _draft;
  std::vector<std::string>  _targets;
  std::string               _constant;
  bool                      _branches;

  void parseClause(const std::string& clause);

  void parseFunction(const std::string& name);

  void parseLoad(const std::vector<std::string>& destinations, const std::string& source);

  void loadRegister(const std::string& name, const std::string& source);

  void loadR(int number, const std::string& source);

  void loadS(int number, const std::string& source);

  void drive(const std::string& operand);

  void driveRegister(int number);

  void loadDestination(const std::string& destination, const std::string& source, ALUFunction aluf);

  void loadT(const std::string& source, ALUFunction aluf);

  void loadFromBus(const std::string& destination, ALUFunction aluf);

  void setMode();

  void refuseMemoryTwice() const;

  void requireDestination(const std::string& name) const;

  void requireSRegisters() const;

  static ALUFunction functionOf(const std::string& source);

  static bool takesTheALU(const std::string& destination);

public:
  MicroInstructionParser(const std::string& clauses, Task task, const MicroSymbols* symbols, ConstantLayout* constants);

  const MicroInstructionDraft& draft() const;

  const std::vector<std::string>& targets() const;

  bool branches() const;

};


#endif
