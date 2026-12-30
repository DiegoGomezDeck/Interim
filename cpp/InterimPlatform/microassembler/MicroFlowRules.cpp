#include "MicroFlowRules.hpp"

#include "microassembler/MicrocodeError.hpp"


static const size_t MOST_TARGETS = 2;

void MicroFlowRules::require(bool condition, const MicroStep& step, const std::string& reason) {
  if (!condition) {
    throw MicrocodeError(step.line(), reason);
  }
}

void MicroFlowRules::check(const Microprogram& program) {
  const std::vector<MicroStep>& steps = program.steps();
  for (const MicroStep& step : steps) {
    require(step.targets().size() <= MOST_TARGETS, step, "more than two targets");
    require(!step.startsTask() || !step.hasTwoTargets(), step, "two targets, but a task starts here");
  }
  for (size_t step = 0; step < steps.size(); step++) {
    for (const int next : program.successorsOf((int) step)) {
      check(steps[step], steps[(size_t) next]);
    }
  }
}

void MicroFlowRules::check(const MicroStep& step, const MicroStep& next) {
  const MicroInstructionDraft& draft = step.draft();
  require(!step.branches() || next.hasTwoTargets(), step, "a branch, but the next microinstruction names one target");
  require(step.branches() || !next.hasTwoTargets(), next, "two targets, but the microinstruction before it does not branch");
  if (draft.performs(SpecialFunction1::TASK)) {
    require(!next.branches(), step, "the microinstruction after a TASK cannot branch");
    require(!next.draft().performs(SpecialFunction1::TASK), step, "the microinstruction after a TASK cannot have another");
  }
  if (draft.performs(SpecialFunction1::LOAD_MAR)) {
    require(!next.draft().readsMD() && !next.draft().performs(SpecialFunction2::LOAD_MD), step, "one microinstruction must come between MAR<- and MD");
  }
}
