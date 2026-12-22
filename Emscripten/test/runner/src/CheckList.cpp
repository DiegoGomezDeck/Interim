#include "CheckList.hpp"

#include <utility>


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

void CheckList::take(CheckList&& other) {
  for (auto& check : other._checks) {
    _checks.push_back(std::move(check));
  }
  other._checks.clear();
}
