#ifndef RAMRelatedFunctions_hpp
#define RAMRelatedFunctions_hpp

#include "cpu/ControlRAM.hpp"
#include "cpu/SpecialFunction1.hpp"


class RAMRelatedFunctions {
private:
  ControlRAM* const _controlRAM;
  bool              _writesRAM;

public:
  static const SpecialFunction1 WRTRAM = SpecialFunction1::TASK_SPECIFIC_11;

  explicit RAMRelatedFunctions(ControlRAM* controlRAM);

  static bool isRAMRelated(SpecialFunction1 f1);

  void executeF1(SpecialFunction1 f1);

  void completeWRTRAM(unsigned short m, unsigned short aluOutput);

};


#endif
