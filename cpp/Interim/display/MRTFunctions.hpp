#ifndef MRTFunctions_hpp
#define MRTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "display/DisplayController.hpp"
#include "display/DisplayTaskFunctions.hpp"


class MRTFunctions : public DisplayTaskFunctions {
protected:
  bool definesF2(SpecialFunction2 f2) const;

  int executeDefinedF2(const MicroInstruction& instruction, unsigned short bus);

public:
  explicit MRTFunctions(DisplayController* controller);

};


#endif
