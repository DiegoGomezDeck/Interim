#ifndef DVTFunctions_hpp
#define DVTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "display/DisplayController.hpp"
#include "display/DisplayTaskFunctions.hpp"


class DVTFunctions : public DisplayTaskFunctions {
protected:
  bool definesF2(SpecialFunction2 f2) const;

  int executeDefinedF2(const MicroInstruction& instruction, unsigned short bus);

public:
  static const SpecialFunction2 EVENFIELD = SpecialFunction2::TASK_SPECIFIC_10;

  explicit DVTFunctions(DisplayController* controller);

  void switchedTo();

};


#endif
