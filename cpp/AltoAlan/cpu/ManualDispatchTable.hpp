#ifndef ManualDispatchTable_hpp
#define ManualDispatchTable_hpp

#include "cpu/DispatchMemory.hpp"


class ManualDispatchTable : public DispatchMemory {
private:
  static const int IDISP_PAGE        = 0200;
  static const int JUMP_GROUP        = 0;
  static const int LDA               = 1;
  static const int STA               = 2;
  static const int AUGMENTED         = 3;
  static const int LDA_DISPATCH      = 4;
  static const int STA_DISPATCH      = 5;
  static const int CONVERT_IR_4_TO_7 = 6;
  static const int CONVERT_DISPATCH  = 016;
  static const int CONVERT_IR_3_TO_7 = 016;
  static const int CYCLE             = 0;
  static const int NOPAR             = 2;
  static const int JSRII             = 011;
  static const int JSRIS             = 012;
  static const int SWAT              = 037;
  static const int SWAT_DISPATCH     = 017;
  static const int TRAP_DISPATCH     = 016;

  static int ir1To2(int ir1To7);

  static int ir3To4(int ir1To7);

  static int ir3To7(int ir1To7);

  static int ir4To7(int ir1To7);

  static int ir5(int ir1To7);

  static int idisp(int ir1To7);

  static int idispOfIR4To7(int ir4To7);

  static int acsource(int ir1To7);

  static int acsourceOfIR3To7(int ir3To7);

public:
  int read(int address) const;

};


#endif
