#ifndef MuFlowRules_hpp
#define MuFlowRules_hpp

#include "microassembler/MicroInstructionDraft.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>


class MuFlowRules {
public:
  struct Step {
    std::string           place;
    MicroInstructionDraft draft;
    int                   next;
  };

private:
  const std::map<int, Step>& _steps;
  std::set<int>              _afterBranch;
  std::set<int>              _afterSWMODE;
  std::vector<std::string>   _warnings;

  void followBranches();

  std::vector<int> successorsOf(int address) const;

  void checkAlone(const Step& step);

  void check(const Step& step, int successor);

  void check(const Step& step, const Step& next);

  void warnIf(bool condition, const Step& step, const std::string& reason);

public:
  explicit MuFlowRules(const std::map<int, Step>& steps);

  const std::vector<std::string>& warnings() const;

};


#endif
