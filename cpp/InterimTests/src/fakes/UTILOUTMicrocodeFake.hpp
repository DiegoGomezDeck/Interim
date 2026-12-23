#ifndef UTILOUTMicrocodeFake_hpp
#define UTILOUTMicrocodeFake_hpp

#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "fakes/MicroWords.hpp"
#include "system/AltoHardware.hpp"


class UTILOUTMicrocodeFake : public MicroInstructionMemoryFake {
private:
  static const unsigned short UTILOUT          = 0177016;
  static const int            ADDRESS_REGISTER = 6;
  static const int            WORD_REGISTER    = 7;
  static const int            WAIT_MEMORY      = 020;
  static const int            STORE_WORD       = 021;
  static const int            LOOP             = 022;

public:
  static constexpr int CYCLES = 10;

  UTILOUTMicrocodeFake() {
    store(0, MicroWords::rsel(ADDRESS_REGISTER) | MicroWords::f1(SpecialFunction1::LOAD_MAR) | MicroWords::next(WAIT_MEMORY));
    store(WAIT_MEMORY, MicroWords::next(STORE_WORD));
    store(STORE_WORD, MicroWords::rsel(WORD_REGISTER) | MicroWords::f2(SpecialFunction2::LOAD_MD) | MicroWords::next(LOOP));
    store(LOOP, MicroWords::next(LOOP));
  }

  static void storeAtUTILOUT(AltoHardware* machine, unsigned short word) {
    machine->loadableRegisters().loadR(ADDRESS_REGISTER, UTILOUT);
    machine->loadableRegisters().loadR(WORD_REGISTER, word);
    machine->run(CYCLES);
  }

};


#endif
