#ifndef EmulatorFunctions_hpp
#define EmulatorFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/DispatchMemory.hpp"
#include "cpu/EthernetInterface.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/NoEthernetInterface.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SIOBoard.hpp"
#include "cpu/SRegisterFunctions.hpp"
#include "cpu/Shifter.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "words/Word16Field.hpp"


class EmulatorFunctions : public TaskSpecificFunctions {
private:
  static const int              ACCUMULATOR_BITS  = 3;
  static const int              NONE              = 0;
  static const int              NEXT_6            = 010;
  static const int              IDISP_PAGE        = 0200;
  static const int              SH_COMPLEMENT     = 3;
  static const unsigned short   SOFTWARE_BOOT     = 0100000;
  static const unsigned short   ETHERNET_COMMANDS = 3;
  static const int              MAX_SIO_BOARDS    = 4;
  static const SpecialFunction2 F2_17             = SpecialFunction2::TASK_SPECIFIC_17;
  static const Word16Field      BUS_0;
  static const Word16Field      BUS_5_TO_7;
  static const Word16Field      BUS_15;
  static const Word16Field      IR_0;
  static const Word16Field      IR_1_TO_2;
  static const Word16Field      IR_1_TO_7;
  static const Word16Field      IR_3_TO_4;
  static const Word16Field      IR_8_TO_9;
  static const Word16Field      IR_12;

  SRegisterFunctions* const   _sRegisters;
  const Shifter               _shifter;
  const DispatchMemory* const _dispatch;
  NoEthernetInterface         _noEthernet;
  EthernetInterface*          _ethernet;
  bool                        _softwareBootRequested;
  SIOBoard*                   _sioBoards[MAX_SIO_BOARDS];
  int                         _sioBoardCount;

  bool isEmulated(SpecialFunction2 f2) const;

  bool decodesACSOURCE(SpecialFunction2 f2) const;

  int accumulator(const MicroInstruction& instruction, int irField) const;

  void doNovelShifts(const MicroInstruction& instruction, Registers* registers) const;

  void doMagicShifts(const MicroInstruction& instruction, Registers* registers) const;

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

  EmulatorFunctions(SRegisterFunctions* sRegisters, const DispatchMemory* dispatch);

  void connectEthernet(EthernetInterface* ethernet);

  void connectSIOBoard(SIOBoard* board);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short busAND(const MicroInstruction& instruction);

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void block();

  void switchedTo();

  void executing();

  bool isSoftwareBootRequested() const;

  void clearSoftwareBootRequest();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
