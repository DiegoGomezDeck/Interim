#include "ManualDispatchTable.hpp"


int ManualDispatchTable::read(int address) const {
  if (address >= IDISP_PAGE) {
    return idisp(address - IDISP_PAGE);
  }
  return acsource(address);
}

int ManualDispatchTable::ir1To2(int ir1To7) {
  return (ir1To7 >> 5) & 3;
}

int ManualDispatchTable::ir3To4(int ir1To7) {
  return (ir1To7 >> 3) & 3;
}

int ManualDispatchTable::ir3To7(int ir1To7) {
  return ir1To7 & 037;
}

int ManualDispatchTable::ir4To7(int ir1To7) {
  return ir1To7 & 017;
}

int ManualDispatchTable::ir5(int ir1To7) {
  return (ir1To7 >> 2) & 1;
}

int ManualDispatchTable::idisp(int ir1To7) {
  switch (ir1To2(ir1To7)) {
    case JUMP_GROUP:
      return ir3To4(ir1To7);
    case LDA:
      return LDA_DISPATCH;
    case STA:
      return STA_DISPATCH;
    default:
      return idispOfIR4To7(ir4To7(ir1To7));
  }
}

int ManualDispatchTable::idispOfIR4To7(int ir4To7) {
  switch (ir4To7) {
    case 0:
      return 1;
    case 1:
      return 0;
    case CONVERT_IR_4_TO_7:
      return CONVERT_DISPATCH;
    case CONVERT_DISPATCH:
      return CONVERT_IR_4_TO_7;
    default:
      return ir4To7;
  }
}

int ManualDispatchTable::acsource(int ir1To7) {
  if (ir1To2(ir1To7) != AUGMENTED) {
    return ir5(ir1To7);
  }
  return acsourceOfIR3To7(ir3To7(ir1To7));
}

int ManualDispatchTable::acsourceOfIR3To7(int ir3To7) {
  switch (ir3To7) {
    case CYCLE:
      return 2;
    case 1:
      return 5;
    case NOPAR:
      return 3;
    case 3:
      return 6;
    case 4:
      return 7;
    case JSRII:
    case JSRIS:
      return 4;
    case CONVERT_IR_3_TO_7:
      return 1;
    case SWAT:
      return SWAT_DISPATCH;
    default:
      return TRAP_DISPATCH;
  }
}
