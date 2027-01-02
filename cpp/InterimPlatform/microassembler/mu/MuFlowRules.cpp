#include "MuFlowRules.hpp"

#include "words/Octal.hpp"

#include <algorithm>


static const int REFRESH_RSELECT = 037;

static bool branches(const MicroInstructionDraft& draft) {
  return draft.performs(SpecialFunction2::BUS_EQUALS_ZERO) || draft.performs(SpecialFunction2::SH_LESS_THAN_ZERO) ||
         draft.performs(SpecialFunction2::SH_EQUALS_ZERO) || draft.performs(SpecialFunction2::ALUCY);
}

static bool refersToMD(const MicroInstructionDraft& draft) {
  return draft.readsMD() || draft.performs(SpecialFunction2::LOAD_MD);
}

MuFlowRules::MuFlowRules(const std::map<int, Step>& steps) :
  _steps(steps),
  _afterBranch(),
  _afterSWMODE(),
  _warnings()
{
  followBranches();
  for (const std::pair<const int, Step>& step : _steps) {
    checkAlone(step.second);
    for (const int successor : successorsOf(step.first)) {
      check(step.second, successor);
    }
  }
}

void MuFlowRules::followBranches() {
  size_t known = 0;
  do {
    known = _afterBranch.size() + _afterSWMODE.size();
    for (const std::pair<const int, Step>& step : _steps) {
      const std::vector<int> successors = successorsOf(step.first);
      if (branches(step.second.draft)) {
        _afterBranch.insert(successors.begin(), successors.end());
      }
      if (step.second.draft.performs(SpecialFunction1::TASK_SPECIFIC_10)) {
        _afterSWMODE.insert(successors.begin(), successors.end());
      }
    }
  } while (_afterBranch.size() + _afterSWMODE.size() != known);
}

std::vector<int> MuFlowRules::successorsOf(int address) const {
  if (_afterSWMODE.count(address) != 0) {
    return {};
  }
  const int next = _steps.at(address).next;
  if (_afterBranch.count(address) != 0 && next % 2 == 0) {
    return {next, next + 1};
  }
  return {next};
}

void MuFlowRules::checkAlone(const Step& step) {
  if (step.draft.performs(SpecialFunction1::LOAD_MAR)) {
    warnIf(step.draft.readsMD(), step, "MAR_ cannot take MD, which is of the previous reference");
    warnIf(step.draft.readsConstant() && step.draft.selectsR(REFRESH_RSELECT), step, "a reference to this constant is a refresh, as its RSELECT is 37");
  }
}

void MuFlowRules::check(const Step& step, int successor) {
  const std::map<int, Step>::const_iterator next = _steps.find(successor);
  if (next != _steps.end()) {
    check(step, next->second);
  }
  else {
    warnIf(true, step, "a branch goes to address " + Octal::text(successor) + ", where there is no microinstruction");
  }
}

void MuFlowRules::check(const Step& step, const Step& next) {
  if (step.draft.performs(SpecialFunction1::TASK)) {
    warnIf(branches(next.draft) || next.draft.performs(SpecialFunction2::BUS), next, "the microinstruction after a TASK cannot branch");
    warnIf(next.draft.performs(SpecialFunction1::TASK) && &next != &step, step, "the microinstruction after a TASK cannot have another");
  }
  if (step.draft.performs(SpecialFunction1::LOAD_MAR)) {
    warnIf(refersToMD(next.draft), step, "one microinstruction must come between MAR_ and MD");
  }
}

void MuFlowRules::warnIf(bool condition, const Step& step, const std::string& reason) {
  const std::string warning = step.place + ": " + reason;
  if (condition && std::find(_warnings.begin(), _warnings.end(), warning) == _warnings.end()) {
    _warnings.push_back(warning);
  }
}

const std::vector<std::string>& MuFlowRules::warnings() const {
  return _warnings;
}
