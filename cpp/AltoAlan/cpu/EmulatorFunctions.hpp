#ifndef EmulatorFunctions_hpp
#define EmulatorFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/DispatchMemory.hpp"
#include "cpu/EthernetInterface.hpp"
#include "cpu/ManualDispatchTable.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/NoEthernetInterface.hpp"
#include "cpu/Registers.hpp"
#include "cpu/Shifter.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "words/Word16Field.hpp"


class EmulatorFunctions : public TaskSpecificFunctions {
private:
  static const int            BUS_0_TO_7        = 0177400;
  static const int            ACCUMULATOR_BITS  = 3;
  static const int            NONE              = 0;
  static const int            NEXT_6            = 010;
  static const int            IDISP_PAGE        = 0200;
  static const int            SH_COMPLEMENT     = 3;
  static const int            COM               = 0;
  static const int            MOV               = 2;
  static const int            AND               = 7;
  static const int            CY_Z              = 1;
  static const int            CY_O              = 2;
  static const int            CY_C              = 3;
  static const int            SKP               = 1;
  static const int            SZC               = 2;
  static const int            SNC               = 3;
  static const int            SZR               = 4;
  static const int            SNR               = 5;
  static const int            SEZ               = 6;
  static const int            SBN               = 7;
  static const unsigned short ALL_ONES          = 0177777;
  static const unsigned short SOFTWARE_BOOT     = 0100000;
  static const unsigned short ORBIT             = 4;
  static const unsigned short TRIDENT_OUTPUT    = 020;
  static const unsigned short TRIDENT_INPUT     = 040;
  static const unsigned short ETHERNET_COMMANDS = 3;
  static const int            LREG              = 0;
  static const Word16Field    BUS_0;
  static const Word16Field    BUS_5_TO_7;
  static const Word16Field    BUS_15;
  static const Word16Field    IR_0;
  static const Word16Field    IR_1_TO_2;
  static const Word16Field    IR_1_TO_7;
  static const Word16Field    IR_3_TO_4;
  static const Word16Field    IR_5_TO_7;
  static const Word16Field    IR_6_TO_7;
  static const Word16Field    IR_8;
  static const Word16Field    IR_8_TO_9;
  static const Word16Field    IR_8_TO_15;
  static const Word16Field    IR_10_TO_11;
  static const Word16Field    IR_12;
  static const Word16Field    IR_13_TO_15;

  const ControlMemoryConfiguration* _configuration;
  const Shifter                     _shifter;
  ManualDispatchTable               _manualDispatchTable;
  const DispatchMemory*             _dispatch;
  NoEthernetInterface               _noEthernet;
  EthernetInterface*                _ethernet;
  bool                              _softwareBootRequested;
  int                               _sRegisterBank;

  bool isEmulated(SpecialFunction1 f1) const;

  bool isEmulated(SpecialFunction2 f2) const;

  int accumulator(const MicroInstruction& instruction, int irField) const;

  void doNovelShifts(const MicroInstruction& instruction, Registers* registers) const;

  void doMagicShifts(const MicroInstruction& instruction, Registers* registers) const;

  bool skips(unsigned short ir, unsigned short result, bool carry) const;

  bool carryOfCY(unsigned short ir, bool carry) const;

  bool carryOfFunction(unsigned short ir, bool carry, bool aluc0) const;

  int modify(SpecialFunction2 f2, unsigned short bus, unsigned short ir) const;

  int firstLevelDispatch(unsigned short bus) const;

  int idisp(unsigned short ir) const;

  int shComplement(unsigned short ir) const;

  int acsource(unsigned short ir) const;

  void startf(unsigned short bus);

public:
  static const SpecialFunction1 ESRB           = SpecialFunction1::TASK_SPECIFIC_15;
  static const SpecialFunction1 RSNF           = SpecialFunction1::TASK_SPECIFIC_16;
  static const SpecialFunction1 STARTF         = SpecialFunction1::TASK_SPECIFIC_17;
  static const BusSource        READ_SLOCATION = BusSource::TASK_SPECIFIC_3;
  static const BusSource        LOAD_SLOCATION = BusSource::TASK_SPECIFIC_4;
  static const SpecialFunction2 BUSODD         = SpecialFunction2::TASK_SPECIFIC_10;
  static const SpecialFunction2 MAGIC          = SpecialFunction2::TASK_SPECIFIC_11;
  static const SpecialFunction2 LOAD_DNS       = SpecialFunction2::TASK_SPECIFIC_12;
  static const SpecialFunction2 ACDEST         = SpecialFunction2::TASK_SPECIFIC_13;
  static const SpecialFunction2 LOAD_IR        = SpecialFunction2::TASK_SPECIFIC_14;
  static const SpecialFunction2 IDISP          = SpecialFunction2::TASK_SPECIFIC_15;
  static const SpecialFunction2 ACSOURCE       = SpecialFunction2::TASK_SPECIFIC_16;

  explicit EmulatorFunctions(const ControlMemoryConfiguration* configuration);

  void configure(const ControlMemoryConfiguration* configuration);

  void connectEthernet(EthernetInterface* ethernet);

  void configureDispatchPROM(const DispatchMemory* dispatch);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short f1BusSource(const MicroInstruction& instruction) const;

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void block();

  void switchedTo();

  void executing();

  unsigned short disp(unsigned short ir) const;

  bool isSoftwareBootRequested() const;

  void clearSoftwareBootRequest();

  void resetSRegisterBank();

};


#endif
