#include "doctest.h"

#include "cpu/MicroInstruction.hpp"
#include "cpu/TaskAnswers.hpp"
#include "fakes/MicroWords.hpp"


static const int            R5       = 5;
static const int            R7       = 7;
static const unsigned short ALL_ONES = 0177777;

static bool areThoseOfNoTask(const TaskAnswers& answers, int rsel) {
  return answers.isEmulated() && answers.rsel() == rsel && answers.busAND() == ALL_ONES && !answers.replacesLoadR();
}

TEST_CASE("TaskAnswers start as those of a task that adds nothing to the microinstruction: it is emulated, selects the R register of its RSELECT, ANDs all ones onto the BUS and loads R") {
  TaskAnswers answers;
  answers.startFor(MicroInstruction(MicroWords::rsel(R5)));
  CHECK(areThoseOfNoTask(answers, R5));
}

TEST_CASE("TaskAnswers keep what a task answers: the R register it selects, the word it ANDs onto the BUS, that it replaces the load of R, and that it does not emulate the microinstruction") {
  const unsigned short status = 0070707;
  TaskAnswers          answers;
  answers.startFor(MicroInstruction(MicroWords::rsel(R5)));
  answers.selectR(R7);
  answers.andOntoTheBUS(status);
  answers.replaceLoadR();
  CHECK(answers.isEmulated());
  answers.refuse();
  CHECK(answers.rsel()   == R7);
  CHECK(answers.busAND() == status);
  CHECK(answers.replacesLoadR());
  CHECK_FALSE(answers.isEmulated());
}

TEST_CASE("TaskAnswers started for the next microinstruction forget what the task answered of the one before") {
  TaskAnswers answers;
  answers.selectR(R5);
  answers.andOntoTheBUS(0);
  answers.replaceLoadR();
  answers.refuse();
  answers.startFor(MicroInstruction(MicroWords::rsel(R7)));
  CHECK(areThoseOfNoTask(answers, R7));
}
