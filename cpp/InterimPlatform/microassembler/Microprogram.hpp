#ifndef Microprogram_hpp
#define Microprogram_hpp

#include "microassembler/ConstantLayout.hpp"
#include "microassembler/MicroStep.hpp"
#include "microassembler/MicroSymbols.hpp"
#include "microassembler/SourceLine.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>


class Microprogram {
private:
  MicroSymbols               _symbols;
  ConstantLayout             _constants;
  std::vector<MicroStep>     _steps;
  std::map<std::string, int> _labels;
  std::set<Task>             _tasks;
  Task                       _task;
  bool                       _taskStarts;

  void readDirective(const std::string& text);

  void startTask(const std::string& name);

  int taskNumber(const std::string& name) const;

  void readInstruction(int line, const std::string& text);

  void define(const std::string& label);

  int successorNamed(const std::string& target, const MicroStep& step) const;

  int stepAfter(int step) const;

public:
  Microprogram();

  void read(const SourceLine& line);

  const std::vector<MicroStep>& steps() const;

  const ConstantLayout& constants() const;

  std::vector<int> successorsOf(int step) const;

};


#endif
