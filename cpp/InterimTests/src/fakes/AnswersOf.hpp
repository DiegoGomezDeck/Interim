#ifndef AnswersOf_hpp
#define AnswersOf_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/TaskAnswers.hpp"
#include "cpu/TaskSpecificFunctions.hpp"


class AnswersOf {
public:
  static TaskAnswers task(TaskSpecificFunctions* functions, const MicroInstruction& instruction) {
    TaskAnswers     answers;
    const Registers registers;
    answers.startFor(instruction);
    functions->answer(instruction, registers, &answers);
    return answers;
  }
};


#endif
