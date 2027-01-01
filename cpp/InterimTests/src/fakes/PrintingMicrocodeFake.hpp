#ifndef PrintingMicrocodeFake_hpp
#define PrintingMicrocodeFake_hpp

#include "cpu/EmulatorFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "disk/DiskFunctions.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "fakes/MicroWords.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "system/AltoHardware.hpp"


class PrintingMicrocodeFake : public MicroInstructionMemoryFake {
private:
  static const unsigned short PRINTERS         = 4;
  static const unsigned short PRINT_REQUEST    = 060001;
  static const unsigned short NO_PRINT_REQUEST = 060000;
  static const int            EMULATOR_TASK_AT = 2;
  static const int            ORBIT_START_AT   = 1;
  static const int            ORBIT_LOWER_AT   = 060;
  static const int            KSEC_START_AT    = 4;
  static const int            KSEC_BLOCK_AT    = 041;
  static const int            KSEC_TASK_AT     = 040;

public:
  PrintingMicrocodeFake() :
    MicroInstructionMemoryFake()
  {
    const unsigned int task       = MicroWords::f1(SpecialFunction1::TASK);
    const unsigned int block      = MicroWords::f1(SpecialFunction1::BLOCK);
    const unsigned int clrstat    = MicroWords::f1(DiskFunctions::CLRSTAT);
    const unsigned int startf     = MicroWords::f1(EmulatorFunctions::STARTF);
    const unsigned int rosCommand = MicroWords::f2(OrbitFunctions::ORBITROSCMD);
    store(0, MicroWords::rsel(5) | startf | EMULATOR_TASK_AT);
    store(EMULATOR_TASK_AT, task | EMULATOR_TASK_AT);
    store(ORBIT_START_AT, MicroWords::rsel(6) | rosCommand | ORBIT_LOWER_AT);
    store(ORBIT_LOWER_AT, MicroWords::rsel(7) | rosCommand | ORBIT_START_AT);
    store(KSEC_START_AT, clrstat | KSEC_BLOCK_AT);
    store(KSEC_BLOCK_AT, block | KSEC_TASK_AT);
    store(KSEC_TASK_AT, task | KSEC_TASK_AT);
  }

  static void requestSheetsIn(AltoHardware* machine) {
    machine->loadableRegisters().loadR(5, PRINTERS);
    machine->loadableRegisters().loadR(6, PRINT_REQUEST);
    machine->loadableRegisters().loadR(7, NO_PRINT_REQUEST);
  }

};


#endif
