#include "MicroFunctions.hpp"

#include <map>
#include <set>
#include <stdexcept>


static const std::map<std::string, SpecialFunction1> F1_OF_EVERY_TASK = {
  {"TASK",  SpecialFunction1::TASK},
  {"BLOCK", SpecialFunction1::BLOCK}
};

static const std::map<std::string, SpecialFunction2> F2_OF_EVERY_TASK = {
  {"BUS=0", SpecialFunction2::BUS_EQUALS_ZERO},
  {"SH<0",  SpecialFunction2::SH_LESS_THAN_ZERO},
  {"SH=0",  SpecialFunction2::SH_EQUALS_ZERO},
  {"ALUCY", SpecialFunction2::ALUCY}
};

static const std::map<Task, std::map<std::string, SpecialFunction1>> F1_OF_A_TASK = {
  {Task::KSEC, {{"CLRSTAT", SpecialFunction1::TASK_SPECIFIC_14}}}
};

static const std::map<Task, std::map<std::string, SpecialFunction2>> F2_OF_A_TASK = {
  {Task::DVT, {{"EVENFIELD", SpecialFunction2::TASK_SPECIFIC_10}}}
};

static const std::map<Task, std::map<std::string, SpecialFunction1>> F1_FROM_THE_BUS = {
  {Task::KSEC, {{"KCOMM", SpecialFunction1::TASK_SPECIFIC_15}}}
};

static const std::map<Task, std::map<std::string, SpecialFunction2>> F2_FROM_THE_BUS = {
  {Task::DWT,  {{"DDR",     SpecialFunction2::TASK_SPECIFIC_10}}},
  {Task::CURT, {{"XPREG",   SpecialFunction2::TASK_SPECIFIC_10}, {"CSR", SpecialFunction2::TASK_SPECIFIC_11}}},
  {Task::DHT,  {{"SETMODE", SpecialFunction2::TASK_SPECIFIC_11}}}
};

static const std::set<std::string> BRANCHES = {"BUS=0", "SH<0", "SH=0", "ALUCY", "EVENFIELD"};

static const std::string NO_ACTIVITY = "NOP";
static const std::string STORE       = "MD";

template <typename Function>
static const Function* find(const std::map<std::string, Function>& functions, const std::string& name) {
  const auto found = functions.find(name);
  return found == functions.end() ? nullptr : &found->second;
}

template <typename Function>
static const Function* findOf(const std::map<Task, std::map<std::string, Function>>& functions, Task task, const std::string& name) {
  const auto found = functions.find(task);
  return found == functions.end() ? nullptr : find(found->second, name);
}

template <typename Function>
static bool performFound(const Function* function, MicroInstructionDraft* draft) {
  if (function != nullptr) {
    draft->perform(*function);
  }
  return function != nullptr;
}

void MicroFunctions::perform(const std::string& name, Task task, MicroInstructionDraft* draft) {
  if (name == NO_ACTIVITY) {
    return;
  }
  if (!performFound(find(F1_OF_EVERY_TASK, name), draft) && !performFound(find(F2_OF_EVERY_TASK, name), draft) &&
      !performFound(findOf(F1_OF_A_TASK, task, name), draft) && !performFound(findOf(F2_OF_A_TASK, task, name), draft)) {
    throw std::invalid_argument("unknown function " + name);
  }
}

bool MicroFunctions::isBusDestination(const std::string& name, Task task) {
  return name == STORE || findOf(F1_FROM_THE_BUS, task, name) != nullptr || findOf(F2_FROM_THE_BUS, task, name) != nullptr;
}

void MicroFunctions::loadFromBus(const std::string& destination, Task task, MicroInstructionDraft* draft) {
  if (destination == STORE) {
    draft->perform(SpecialFunction2::LOAD_MD);
  } else if (!performFound(findOf(F1_FROM_THE_BUS, task, destination), draft)) {
    performFound(findOf(F2_FROM_THE_BUS, task, destination), draft);
  }
}

bool MicroFunctions::branches(const std::string& name) {
  return BRANCHES.count(name) != 0;
}
