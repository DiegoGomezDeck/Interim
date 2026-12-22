#include "CheckList.hpp"


Check* CheckList::add(const FunctionCheck::Run& run) {
  _checks.push_back(std::make_unique<FunctionCheck>(run));
  return _checks.back().get();
}

std::vector<Check*> CheckList::all() const {
  std::vector<Check*> checks;
  for (const auto& check : _checks) {
    checks.push_back(check.get());
  }
  return checks;
}
