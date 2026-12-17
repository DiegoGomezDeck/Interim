#ifndef ALUFunction_hpp
#define ALUFunction_hpp


enum class ALUFunction {
  BUS                 = 0,
  T                   = 1,
  BUS_OR_T            = 2,
  BUS_AND_T           = 3,
  BUS_XOR_T           = 4,
  BUS_PLUS_1          = 5,
  BUS_MINUS_1         = 6,
  BUS_PLUS_T          = 7,
  BUS_MINUS_T         = 010,
  BUS_MINUS_T_MINUS_1 = 011,
  BUS_PLUS_T_PLUS_1   = 012,
  BUS_PLUS_SKIP       = 013,
  BUS_DOT_T           = 014,
  BUS_AND_NOT_T       = 015,
  UNDEFINED_16        = 016,
  UNDEFINED_17        = 017
};


#endif
