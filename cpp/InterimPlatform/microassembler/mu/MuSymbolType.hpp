#ifndef MuSymbolType_hpp
#define MuSymbolType_hpp


enum class MuSymbolType {
  ILLEGAL          = 000,
  ADDRESS          = 002,
  R_DESTINATION    = 003,
  R_SOURCE         = 004,
  CONSTANT         = 005,
  BUS_SOURCE       = 006,
  F1               = 007,
  F1_DESTINATION   = 010,
  F1_SHIFT         = 011,
  F2               = 012,
  F2_DESTINATION   = 013,
  F2_R_DESTINATION = 014,
  F2_R_SOURCE      = 015,
  L_SOURCE         = 017,
  L_DESTINATION    = 020,
  F3               = 021,
  F3_DESTINATION   = 022,
  F3_SOURCE        = 023,
  ALUF             = 024,
  T_DESTINATION    = 025,
  T_SOURCE         = 026,
  MAGIC_SHIFT      = 031,
  MASK_CONSTANT    = 032,
  F2_BUS_SOURCE    = 033,
  F1_BUS_SOURCE    = 034,
  XMAR_DESTINATION = 035
};


#endif
