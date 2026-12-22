#ifndef MicroWords_hpp
#define MicroWords_hpp

#include "cpu/ALUFunction.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"


class MicroWords {
private:
  static constexpr int RSEL_OFFSET = 27;
  static constexpr int ALUF_OFFSET = 23;
  static constexpr int BS_OFFSET   = 20;
  static constexpr int F1_OFFSET   = 16;
  static constexpr int F2_OFFSET   = 12;

public:
  static constexpr unsigned int LOAD_T = 1u << 11;
  static constexpr unsigned int LOAD_L = 1u << 10;

  static constexpr unsigned int rsel(int rsel) {
    return (unsigned int) rsel << RSEL_OFFSET;
  }

  static constexpr unsigned int aluf(ALUFunction aluf) {
    return (unsigned int) aluf << ALUF_OFFSET;
  }

  static constexpr unsigned int bs(BusSource bs) {
    return (unsigned int) bs << BS_OFFSET;
  }

  static constexpr unsigned int f1(SpecialFunction1 f1) {
    return (unsigned int) f1 << F1_OFFSET;
  }

  static constexpr unsigned int f2(SpecialFunction2 f2) {
    return (unsigned int) f2 << F2_OFFSET;
  }

  static constexpr unsigned int next(int next) {
    return (unsigned int) next;
  }

};


#endif
