#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "disk/DiskFunctions.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/ClockStopObserverSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/DispatchMemoryFake.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/TaskSpecificFunctionsSpy.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/MainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "system/AltoISystemType.hpp"
#include "timing/CycleClock.hpp"
#include "trident/TridentGeometry.hpp"


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

class TaskingMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int TASK = 2u << 16;

  const MicroInstruction _task;

public:
  TaskingMicroInstructionMemoryFake() :
  _task(TASK)
  {
  }

  const MicroInstruction& read(int address) const override {
    return _task;
  }
};

class RSNFMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int BUS_NONE_RSNF_LOAD_L = (2u << 20) | (016u << 16) | (1u << 10);

  const MicroInstruction _rsnf;

public:
  RSNFMicroInstructionMemoryFake() :
  _rsnf(BUS_NONE_RSNF_LOAD_L)
  {
  }

  const MicroInstruction& read(int address) const override {
    return _rsnf;
  }
};

class ACSOURCEMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int ACSOURCE_TO_2 = (2u << 20) | (016u << 12) | 2u;
  static const unsigned int GO_TO_100     = (2u << 20) | 0100u;

  const MicroInstruction _acsource;
  const MicroInstruction _goTo100;

public:
  ACSOURCEMicroInstructionMemoryFake() :
  _acsource(ACSOURCE_TO_2),
  _goTo100(GO_TO_100)
  {
  }

  const MicroInstruction& read(int address) const override {
    return address == 0 ? _acsource : _goTo100;
  }
};

class UnemulatedF2MicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int GO_TO_1 = (2u << 20) | 1u;
  static const unsigned int F2_17   = (2u << 20) | (017u << 12);

  const MicroInstruction _goTo1;
  const MicroInstruction _f2_17;

public:
  UnemulatedF2MicroInstructionMemoryFake() :
  _goTo1(GO_TO_1),
  _f2_17(F2_17)
  {
  }

  const MicroInstruction& read(int address) const override {
    return address == 0 ? _goTo1 : _f2_17;
  }
};

class StoringMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const int          WORDS    = 1024;
  static const unsigned int LOAD_MAR = 1u << 16;
  static const unsigned int LOAD_MD  = 6u << 12;

  const MicroInstruction* _instructions[WORDS];

public:
  StoringMicroInstructionMemoryFake() {
    for (int address = 0; address < WORDS; address++) {
      _instructions[address] = new MicroInstruction((address % 2 == 0 ? LOAD_MAR : LOAD_MD) | (unsigned int) ((address + 1) % WORDS));
    }
  }

  ~StoringMicroInstructionMemoryFake() {
    for (int address = 0; address < WORDS; address++) {
      delete _instructions[address];
    }
  }

  const MicroInstruction& read(int address) const override {
    return *_instructions[address];
  }
};

class RDRAMMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int RDRAM         = 012u << 16;
  static const int          ADDRESS_COUNT = 1024;

  std::vector<MicroInstruction> _rdrams;

public:
  RDRAMMicroInstructionMemoryFake() :
  _rdrams()
  {
    for (int address = 0; address < ADDRESS_COUNT; address++) {
      _rdrams.push_back(MicroInstruction(RDRAM | (unsigned int) ((address + 1) % ADDRESS_COUNT)));
    }
  }

  const MicroInstruction& read(int address) const override {
    return _rdrams[(size_t) address];
  }
};

class WaitAfterWRTRAMMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int MAR_FROM_R0 = (1u << 16) | 1u;
  static const unsigned int WRTRAM      = (011u << 16) | 2u;
  static const unsigned int L_FROM_MD   = (5u << 20) | (1u << 10) | 3u;
  static const unsigned int NOTHING     = 3u;

  const MicroInstruction _mar;
  const MicroInstruction _wrtram;
  const MicroInstruction _lFromMD;
  const MicroInstruction _nothing;

public:
  WaitAfterWRTRAMMicroInstructionMemoryFake() :
  _mar(MAR_FROM_R0),
  _wrtram(WRTRAM),
  _lFromMD(L_FROM_MD),
  _nothing(NOTHING)
  {
  }

  const MicroInstruction& read(int address) const override {
    if (address == 0) {
      return _mar;
    }
    if (address == 1) {
      return _wrtram;
    }
    return address == 2 ? _lFromMD : _nothing;
  }
};

class StoringDiskSectorTaskMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const int          KSEC_START   = 4;
  static const int          STORE        = 020;
  static const int          KSEC_TASK    = 024;
  static const int          KSEC_BLOCK   = 025;
  static const int          F1_OFFSET    = 16;
  static const int          F2_OFFSET    = 12;
  static const unsigned int LOAD_MAR     = 1u << F1_OFFSET;
  static const unsigned int TASK         = 2u << F1_OFFSET;
  static const unsigned int BLOCK        = 3u << F1_OFFSET;
  static const unsigned int CLRSTAT      = 014u << F1_OFFSET;
  static const unsigned int LOAD_MD      = 6u << F2_OFFSET;

  const MicroInstruction _loadMAR;
  const MicroInstruction _loadMDAndTask;
  const MicroInstruction _clrstat;
  const MicroInstruction _block;
  const MicroInstruction _task;

public:
  StoringDiskSectorTaskMicroInstructionMemoryFake() :
  _loadMAR(LOAD_MAR | (unsigned int) STORE),
  _loadMDAndTask(LOAD_MD | TASK),
  _clrstat(CLRSTAT | (unsigned int) KSEC_BLOCK),
  _block(BLOCK | (unsigned int) KSEC_TASK),
  _task(TASK | (unsigned int) KSEC_START)
  {
  }

  const MicroInstruction& read(int address) const override {
    if (address == KSEC_START) {
      return _clrstat;
    }
    if (address == KSEC_BLOCK) {
      return _block;
    }
    if (address == KSEC_TASK) {
      return _task;
    }
    return address == STORE ? _loadMDAndTask : _loadMAR;
  }
};

class AllOnesConstantMemoryFake : public ConstantMemory {
public:
  unsigned short read(int address) const override {
    return 0177777;
  }
};

class SRegisterBankMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int ESRB_FROM_ALL_ONES = 2u << 20 | 015u << 16 | 1u;
  static const unsigned int L_FROM_S5          = 5u << 27 | 3u << 20 | 1u << 10;

  const MicroInstruction _esrb;
  const MicroInstruction _readS5;

public:
  SRegisterBankMicroInstructionMemoryFake() :
  _esrb(ESRB_FROM_ALL_ONES),
  _readS5(L_FROM_S5)
  {
  }

  const MicroInstruction& read(int address) const override {
    return address == 0 ? _esrb : _readS5;
  }
};

static const unsigned int   L_FROM_S5_AT_3       = 5u << 27 | 3u << 20 | 1u << 10 | 3u;
static const unsigned int   L_FROM_STATUS_AT_3   = 2u << 20 | 010u << 12 | 1u << 10 | 3u;
static const unsigned short RUN_ENABLE_ON        = 040;
static const int            TRIDENT_START_CYCLES = 12;

TEST_CASE("AltoHardware connects a Trident board on request: the emulator's STARTF with AC0 40B wakes task 3, RAM-related by the backpanel wiring, whose _SLOCATION reads S and whose L<- loads M (Trident memo section 4; manual 8.1)") {
  const unsigned short                    word = 0123456;
  const TridentMicroInstructionMemoryFake microcode(L_FROM_S5_AT_3);
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connectTrident();
  alto.loadableRegisters().loadR(5, RUN_ENABLE_ON);
  alto.loadableRegisters().loadS(0, 5, word);
  alto.run(TRIDENT_START_CYCLES);
  CHECK(alto.processor().currentTask()  == Task::TRIDENT_OUTPUT);
  CHECK(alto.processor().registers().l() == word);
  CHECK(alto.processor().registers().m() == word);
}

TEST_CASE("AltoHardware without a Trident board, as the standard Alto: the emulator's STARTF with AC0 40B signals no device and task 3 never runs (manual 1.0 options, appendix C)") {
  const TridentMicroInstructionMemoryFake microcode(L_FROM_S5_AT_3);
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.loadableRegisters().loadR(5, RUN_ENABLE_ON);
  alto.run(TRIDENT_START_CYCLES);
  CHECK(alto.processor().currentTask() != Task::TRIDENT_OUTPUT);
  CHECK_FALSE(alto.isHalted());
}

TEST_CASE("AltoHardware loads a Trident pack into a drive of its Trident board: STATUS in task 3 then shows drive 0 on line and ready, Not On-Line and Not Ready without it (Trident memo section 4)") {
  const unsigned short                    notOnLineNotReady = 0006000;
  const TridentMicroInstructionMemoryFake microcode(L_FROM_STATUS_AT_3);
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            emptyMemory(&devices);
  XMMainMemory                            loadedMemory(&devices);
  TridentPackFake                         pack(TridentGeometry::T80);
  AltoHardware                            empty(&microcode, &constants, &emptyMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardware                            loaded(&microcode, &constants, &loadedMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  empty.connectTrident();
  loaded.connectTrident();
  loaded.loadTridentPack(0, &pack);
  empty.loadableRegisters().loadR(5, RUN_ENABLE_ON);
  loaded.loadableRegisters().loadR(5, RUN_ENABLE_ON);
  empty.run(TRIDENT_START_CYCLES);
  loaded.run(TRIDENT_START_CYCLES);
  CHECK(empty.processor().registers().l()                         == notOnLineNotReady);
  CHECK((loaded.processor().registers().l() & notOnLineNotReady) == 0);
}

class TridentReadMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5     = 5u << 27 | 017u << 16 | 1u;
  static const unsigned int TASK               = 2u << 16 | 1u;
  static const unsigned int CLRSTAT            = 014u << 16 | 030u;
  static const unsigned int BLOCK              = 3u << 16 | 1u;
  static const unsigned int KTAG_FROM_R6       = 6u << 27 | 012u << 12 | 5u;
  static const unsigned int KDTA_FROM_R7       = 7u << 27 | 013u << 12 | 6u;
  static const unsigned int WAIT_AND_TASK      = 2u << 16 | 014u << 12 | 6u;
  static const unsigned int MAR_FROM_R10       = 010u << 27 | 1u << 16 | 020u;
  static const unsigned int MD_FROM_KDTA_AT_20 = 2u << 20 | 6u << 12 | 021u;
  static const unsigned int MAR_FROM_R11       = 011u << 27 | 1u << 16 | 022u;
  static const unsigned int MD_FROM_KDTA_AT_22 = 2u << 20 | 6u << 12 | 023u;
  static const unsigned int TASK_AT_23         = 2u << 16 | 023u;

  const MicroInstruction _startf;
  const MicroInstruction _task;
  const MicroInstruction _clrstat;
  const MicroInstruction _block;
  const MicroInstruction _ktag;
  const MicroInstruction _kdta;
  const MicroInstruction _waitAndTask;
  const MicroInstruction _marFromR10;
  const MicroInstruction _mdFromKDTAAt20;
  const MicroInstruction _marFromR11;
  const MicroInstruction _mdFromKDTAAt22;
  const MicroInstruction _taskAt23;

public:
  TridentReadMicroInstructionMemoryFake() :
  _startf(STARTF_FROM_R5),
  _task(TASK),
  _clrstat(CLRSTAT),
  _block(BLOCK),
  _ktag(KTAG_FROM_R6),
  _kdta(KDTA_FROM_R7),
  _waitAndTask(WAIT_AND_TASK),
  _marFromR10(MAR_FROM_R10),
  _mdFromKDTAAt20(MD_FROM_KDTA_AT_20),
  _marFromR11(MAR_FROM_R11),
  _mdFromKDTAAt22(MD_FROM_KDTA_AT_22),
  _taskAt23(TASK_AT_23)
  {
  }

  const MicroInstruction& read(int address) const override {
    switch (address) {
      case 0:   return _startf;
      case 3:   return _ktag;
      case 4:   return _clrstat;
      case 5:   return _kdta;
      case 6:   return _waitAndTask;
      case 017: return _marFromR10;
      case 020: return _mdFromKDTAAt20;
      case 021: return _marFromR11;
      case 022: return _mdFromKDTAAt22;
      case 023: return _taskAt23;
      case 030: return _block;
      default:  return _task;
    }
  }
};

TEST_CASE("AltoHardware reads a Trident sector's header with hand-written microcode: task 3 sends a Read tag and the count, task 17B stores the words _KDTA takes from the input FIFO with MD<- once 4 words wake it (TriConBody.mu SCOMM, LINK, CONT/II 'MD_ KDTA'; Trident memo section 7)") {
  const TridentReadMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake             constants;
  IOAreaFake                                  devices;
  XMMainMemory                                mainMemory(&devices);
  TridentPackFake                             pack(TridentGeometry::T80);
  AltoHardware                                alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  for (int sector = 0; sector < 9; sector++) {
    pack.write(0, 0, sector, DiskRecord::HEADER, 0, 0123);
    pack.write(0, 0, sector, DiskRecord::HEADER, 1, 0456);
  }
  alto.connectTrident();
  alto.loadTridentPack(0, &pack);
  alto.loadableRegisters().loadR(5, RUN_ENABLE_ON);
  alto.loadableRegisters().loadR(6, 010100);
  alto.loadableRegisters().loadR(7, 3);
  alto.loadableRegisters().loadR(010, 01000);
  alto.loadableRegisters().loadR(011, 01001);
  alto.run(500);
  CHECK_FALSE(alto.isHalted());
  CHECK(mainMemory.read(01000) == 0123);
  CHECK(mainMemory.read(01001) == 0456);
}

static const int          RSEL_SHIFT         = 27;
static const unsigned int LOAD_T_BIT         = 1u << 11;
static const unsigned int LOAD_L_BIT         = 1u << 10;
static const unsigned int BS_SLOCATION       = 3u << 20;
static const unsigned int F1_TASK            = 2u << 16;
static const unsigned int F1_BLOCK           = 3u << 16;
static const unsigned int F1_WRTRAM          = 011u << 16;
static const unsigned int F1_RMR             = 013u << 16;
static const unsigned int F1_CLRSTAT         = 014u << 16;
static const unsigned int F1_STARTF          = 017u << 16;
static const int          HALFWORD_BITS      = 16;
static const int          KSEC_START_AT      = 4;
static const int          KSEC_TASK_AT       = 040;
static const int          KSEC_BLOCK_AT      = 041;
static const int          RAM_WRITES_AT      = 020;
static const int          RAM_WRITE_LENGTH   = 3;
static const int          RMR_AT             = 031;
static const int          BOOT_AT            = 032;
static const int          ORBIT_START_AT     = 1;
static const int          EMULATOR_START_AT  = 0;
static const int          EMULATOR_TASK_AT   = 2;
static const int          R_S                = 4;
static const int          R_RAM_ADDRESS      = 1;
static const int          R_RAM_HIGH         = 2;
static const int          R_RAM_LOW          = 3;
static const int          R_PRINTERS         = 5;
static const int          R_WORD             = 6;
static const int          R_RMR              = 7;
static const int          R_SOFTWARE_BOOT    = 015;
static const int          ORBIT_WRITE        = 0;
static const int          EMULATOR_WRITE     = 010;
static const int          TASK_WRITE         = 020;
static const int          ORBIT_START_CYCLES = 40;
static const int          ORBIT_WAKE_CYCLES  = 8;

static unsigned int fromR(int r) {
  return (unsigned int) r << RSEL_SHIFT;
}

static void storeRAMWrite(MicroInstructionMemoryFake* microcode, int address, int registers) {
  microcode->store(address, fromR(R_RAM_ADDRESS + registers) | LOAD_T_BIT | (unsigned int) (address + 1));
  microcode->store(address + 1, fromR(R_RAM_HIGH + registers) | F1_WRTRAM | LOAD_L_BIT | (unsigned int) (address + 2));
  microcode->store(address + 2, fromR(R_RAM_LOW + registers) | LOAD_L_BIT | (unsigned int) (address + 3));
}

static void loadRAMWrite(AltoHardware* alto, int registers, int address, unsigned int word) {
  const unsigned int written = word ^ MicroInstruction::INVERTED_BITS;
  alto->loadableRegisters().loadR(R_RAM_ADDRESS + registers, (unsigned short) address);
  alto->loadableRegisters().loadR(R_RAM_HIGH + registers, (unsigned short) (written >> HALFWORD_BITS));
  alto->loadableRegisters().loadR(R_RAM_LOW + registers, (unsigned short) written);
}

static void storeOrbitStart(MicroInstructionMemoryFake* microcode, unsigned int orbitMicroInstruction) {
  microcode->store(EMULATOR_START_AT, fromR(R_PRINTERS) | F1_STARTF | EMULATOR_TASK_AT);
  microcode->store(EMULATOR_TASK_AT, F1_TASK | EMULATOR_TASK_AT);
  microcode->store(ORBIT_START_AT, orbitMicroInstruction);
  microcode->store(KSEC_START_AT, F1_CLRSTAT | KSEC_BLOCK_AT);
  microcode->store(KSEC_BLOCK_AT, F1_BLOCK | KSEC_TASK_AT);
  microcode->store(KSEC_TASK_AT, F1_TASK | KSEC_TASK_AT);
}

static void storeOrbitBoot(MicroInstructionMemoryFake* microcode) {
  microcode->store(0, RAM_WRITES_AT);
  storeRAMWrite(microcode, RAM_WRITES_AT, ORBIT_WRITE);
  storeRAMWrite(microcode, RAM_WRITES_AT + RAM_WRITE_LENGTH, EMULATOR_WRITE);
  storeRAMWrite(microcode, RAM_WRITES_AT + 2 * RAM_WRITE_LENGTH, TASK_WRITE);
  microcode->store(RMR_AT, fromR(R_RMR) | F1_RMR | BOOT_AT);
  microcode->store(BOOT_AT, fromR(R_SOFTWARE_BOOT) | F1_STARTF);
  microcode->store(KSEC_START_AT, F1_CLRSTAT | KSEC_BLOCK_AT);
  microcode->store(KSEC_BLOCK_AT, F1_BLOCK | KSEC_TASK_AT);
  microcode->store(KSEC_TASK_AT, F1_TASK | KSEC_TASK_AT);
}

static void loadOrbitBoot(AltoHardware* alto, unsigned int orbitMicroInstruction) {
  const unsigned short sprucePrintRMR = 077764;
  const unsigned short softwareBoot   = 0100000;
  const unsigned short printers       = 4;
  loadRAMWrite(alto, ORBIT_WRITE, ORBIT_START_AT, orbitMicroInstruction);
  loadRAMWrite(alto, EMULATOR_WRITE, EMULATOR_START_AT, fromR(R_PRINTERS) | F1_STARTF | EMULATOR_TASK_AT);
  loadRAMWrite(alto, TASK_WRITE, EMULATOR_TASK_AT, F1_TASK | EMULATOR_TASK_AT);
  alto->loadableRegisters().loadR(R_RMR, sprucePrintRMR);
  alto->loadableRegisters().loadR(R_SOFTWARE_BOOT, softwareBoot);
  alto->loadableRegisters().loadR(R_PRINTERS, printers);
}

TEST_CASE("AltoHardware connects an Orbit board on request: after a boot with RMR 77764B, as SprucePrintMC leaves it, the emulator's STARTF with AC0 4 wakes task 1, which runs in RAM0, a RAM-related task whose L<- loads M (manual 8.1 'at most two other tasks can be made RAM-related', 3.3 SIO, appendix C; Orbit guide 1.4)") {
  const unsigned short            word = 0123456;
  MicroInstructionMemoryFake      microcode;
  const AllOnesConstantMemoryFake constants;
  IOAreaFake                      devices;
  XMMainMemory                    mainMemory(&devices);
  storeOrbitBoot(&microcode);
  AltoHardware                          alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connectOrbit();
  loadOrbitBoot(&alto, fromR(R_WORD) | LOAD_L_BIT | ORBIT_START_AT);
  alto.loadableRegisters().loadR(R_WORD, word);
  alto.run(ORBIT_START_CYCLES);
  CHECK(alto.processor().currentTask()     == Task::ORBIT);
  CHECK(alto.processor().bank(Task::ORBIT) == MicroInstructionBank::RAM0);
  CHECK(alto.processor().registers().l()   == word);
  CHECK(alto.processor().registers().m()   == word);
}

TEST_CASE("AltoHardware with an Orbit board lets the RAM board answer task 1's bus sources: _SLOCATION reads S from task 1's bank (manual 8.1, 8.4)") {
  const unsigned short            word     = 0123456;
  const int                       bank     = 0;
  const unsigned short            printers = 4;
  MicroInstructionMemoryFake      microcode;
  const AllOnesConstantMemoryFake constants;
  IOAreaFake                      devices;
  XMMainMemory                    mainMemory(&devices);
  storeOrbitStart(&microcode, fromR(R_S) | BS_SLOCATION | LOAD_L_BIT | ORBIT_START_AT);
  AltoHardware                          alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connectOrbit();
  alto.loadableRegisters().loadR(R_PRINTERS, printers);
  alto.loadableRegisters().loadS(bank, R_S, word);
  alto.run(ORBIT_WAKE_CYCLES);
  CHECK(alto.processor().currentTask()   == Task::ORBIT);
  CHECK(alto.processor().registers().l() == word);
  CHECK(alto.haltReason() == "");
}

TEST_CASE("AltoHardware without an Orbit board, as the standard Alto: after the same boot the emulator's STARTF with AC0 4 signals no device and task 1 never runs (manual 1.0 options, appendix C)") {
  MicroInstructionMemoryFake      microcode;
  const AllOnesConstantMemoryFake constants;
  IOAreaFake                      devices;
  XMMainMemory                    mainMemory(&devices);
  storeOrbitBoot(&microcode);
  AltoHardware                          alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  loadOrbitBoot(&alto, fromR(R_WORD) | LOAD_L_BIT | ORBIT_START_AT);
  alto.run(ORBIT_START_CYCLES);
  CHECK(alto.processor().currentTask() != Task::ORBIT);
  CHECK_FALSE(alto.isHalted());
}

TEST_CASE("AltoHardware connects the disk controller: its reset wakes KSEC, as RESET' sets STSKENA, so the TASK of the first microinstruction switches to it") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::KSEC);
}

TEST_CASE("AltoHardware answers the functions connected to a task and connects others in their place, so that a host can decorate them: the disk sector task then runs the ones connected") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  TaskSpecificFunctionsSpy                functions(0);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connect(Task::KSEC, &functions);
  CHECK(alto.taskSpecificFunctions(Task::KSEC) == &functions);
  alto.cycle();
  alto.cycle();
  alto.cycle();
  CHECK(functions.executions() == 1);
}

TEST_CASE("AltoHardware connects the parity task: a double-bit error MECR[13] reports wakes PART, 15B, which a TASK switches to and which then loses its wakeup (manual 5.5, appendix D; AIM 217173G sheet 11)") {
  const int                               mecr           = 0177026;
  const unsigned short                    doubleBitWakes = 0177773;
  const int                               address        = 01234;
  const unsigned short                    word           = 0123456;
  const unsigned short                    bits5And6      = 0003000;
  const bool                              normal         = false;
  const bool                              notRefresh     = false;
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  mainMemory.write(mecr, doubleBitWakes);
  mainMemory.write(address, word);
  mainMemory.boards()->write(address, word ^ bits5And6);
  mainMemory.reference(address, Task::EMULATOR, normal, notRefresh);
  mainMemory.clockWAKEPART();
  CHECK(alto.processor().hasWakeup(Task::PART));
  alto.cycle();
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::PART);
  CHECK(!alto.processor().hasWakeup(Task::PART));
  CHECK(!alto.isHalted());
}

TEST_CASE("AltoHardware connects the display controller: its first vertical blank scanline's CLRBUF, at the end of cycle 3912, wakes CURT (216339G sheet 7 a30c, a30d), and a TASK switches to CURT, task 10; the screen it shows starts unlit (Interim 3f3aaaf switched to MRT, CURT not woken in the vertical blank)") {
  const int                               firstVerticalBlankScanline = 3912;
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  for (int cycle = 0; cycle < firstVerticalBlankScanline + 1; cycle++) {
    alto.cycle();
  }
  CHECK(alto.processor().onDeckTask() != Task::CURT);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::CURT);
  CHECK(alto.frameBuffer().isBlack(0, 0));
}

TEST_CASE("AltoHardware keeps the devices' own clocks running while RDRAM stops the processor's system clock: with an RDRAM in every emulator microinstruction the emulator runs one microinstruction every 2 cycles after the first two, as each stopped cycle follows the microinstruction after an RDRAM, and the display still wakes MRT at the end of cycle 3940, at the first HSYNC's fall (manual 8.8 caveat 1; 217812E CRAM3K sh.8; 216339G sheet 12 a8b, a18g, a21c; Interim 685c2bc 3912, with CLRBUF)") {
  const int                             firstHSYNCEnd = 3940;
  const int                             addressCount  = 1024;
  const int                             cycles        = firstHSYNCEnd;
  const RDRAMMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake       constants;
  IOAreaFake                            devices;
  XMMainMemory                          mainMemory(&devices);
  AltoHardware                          alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  for (int cycle = 0; cycle < cycles - 1; cycle++) {
    alto.cycle();
  }
  CHECK(!alto.processor().hasWakeup(Task::MRT));
  alto.cycle();
  CHECK(alto.processor().hasWakeup(Task::MRT));
  CHECK(alto.processor().onDeckAddress() == (cycles / 2 + 1) % addressCount);
}

TEST_CASE("AltoHardware stops its disk controller's KSYSCLK with the processor's system clock: with the emulator and the display tasks storing in a loop, MAR_ then MD_ and TASK, whose memory waits stop the clock in cycles 19601 and 19603, KSEC wakes for the sector mark of cycle 19600 after STSKENA's two KSYSCLK cycles, at the end of cycle 19604, as the disk's SYSCLKA' and SYSCLKB' come from KSYSCLK, which the display board ANDs with STOP' (216389H sheets 16, 17; 216339G sheet 14; 217173G sheet 11 STOP') (unpatched ContrAlto 2 at the end of cycle 19610, Interim with KSYSCLK running at the end of cycle 19602)") {
  const int                                             sectorMarkCycle = 19600;
  const int                                             wakeupCycle     = 19604;
  const StoringDiskSectorTaskMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake                       constants;
  IOAreaFake                                            devices;
  XMMainMemory                                          mainMemory(&devices);
  DiskPackFake                                          pack;
  AltoHardware                                          alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.run(sectorMarkCycle);
  CHECK(!alto.processor().hasWakeup(Task::KSEC));
  alto.run(wakeupCycle - sectorMarkCycle - 1);
  CHECK(!alto.processor().hasWakeup(Task::KSEC));
  alto.cycle();
  CHECK(alto.processor().hasWakeup(Task::KSEC));
}

TEST_CASE("AltoHardware's clock counts the system cycles it has run, 170 ns each, the time a host stamps on what the Alto does") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  const CycleClock*                       clock = alto.clock();
  CHECK(clock->cycles() == 0);
  alto.cycle();
  alto.cycle();
  CHECK(clock->cycles() == 2);
}

TEST_CASE("AltoHardware connects a host interface to its Ethernet controller, which registers as the interface's receiver") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  PacketEncapsulationSpy                  hostInterface;
  alto.connectHostInterface(&hostInterface);
  CHECK(hostInterface.hasReceiver());
}

TEST_CASE("AltoHardware connects a transceiver, the tap on a cable, to its Ethernet controller, which attaches as the transceiver's observer") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  EthernetTransceiverSpy                  transceiver(alto.clock());
  alto.connectTransceiver(&transceiver);
  CHECK(transceiver.hasObserver());
}

TEST_CASE("AltoHardware is built with its Ethernet host address, a jumper on the backplane for the machine's life, which RSNF reads onto BUS[8-15] (manual 3.4)") {
  const int                            hostAddress = 0123;
  const unsigned short                 bus         = 0177523;
  const RSNFMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake      constants;
  IOAreaFake                           devices;
  XMMainMemory                         mainMemory(&devices);
  AltoHardware                         alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, hostAddress);
  alto.cycle();
  CHECK(alto.processor().registers().l() == bus);
}

TEST_CASE("AltoHardware's default Ethernet host address is 42B, which RSNF reads onto BUS[8-15] (manual 3.4)") {
  const unsigned short                 bus = 0177442;
  const RSNFMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake      constants;
  IOAreaFake                           devices;
  XMMainMemory                         mainMemory(&devices);
  AltoHardware                         alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.cycle();
  CHECK(alto.processor().registers().l() == bus);
}

TEST_CASE("AltoHardware's main memory reads the I/O area, 177000B to 177777B, without effects: reading every address twice through the host's devices and DAC gives the same words") {
  const int                               firstIOAddress = 0177000;
  const int                               lastIOAddress  = 0177777;
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  InputDevices                            devices;
  AudioDAC                                dac(&devices);
  XMMainMemory                            mainMemory(&dac);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  devices.keyDown(AltoKey::A);
  devices.mouseButtonDown(MouseButton::RED);
  devices.keysetKeyDown(KeysetKey::KEY_1);
  devices.mouse()->move(3, -2);
  const MainMemory& memory = alto.mainMemory();
  for (int address = firstIOAddress; address <= lastIOAddress; address++) {
    const unsigned short first = memory.read(address, Task::EMULATOR, false);
    CHECK(memory.read(address, Task::EMULATOR, false) == first);
  }
}

TEST_CASE("AltoHardware passes its processor the control memory configuration: with 3K RAM, ESRB<- from a BUS of all ones selects S register bank 7 (manual 8.7)") {
  const int                                     s5    = 5;
  const int                                     bank7 = 7;
  const unsigned short                          word  = 0123456;
  const SRegisterBankMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake               constants;
  const ThreeKRAMConfiguration                  threeKRAM;
  IOAreaFake                                    devices;
  XMMainMemory                                  mainMemory(&devices);
  AltoHardware                                  alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &threeKRAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.loadableRegisters().loadS(bank7, s5, word);
  alto.cycle();
  alto.cycle();
  CHECK(alto.processor().registers().l() == word);
}

TEST_CASE("AltoHardware passes its processor the dispatch PROM: ACSOURCE with IR 0 ORs onto NEXT what the PROM holds at address 0 (manual 3.4)") {
  const int                                dispatchOfIR0 = 5;
  const ACSOURCEMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake          constants;
  DispatchMemoryFake                       dispatch;
  IOAreaFake                               devices;
  XMMainMemory                             mainMemory(&devices);
  AltoHardware                             alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &dispatch, AltoHardware::DEFAULT_HOST_ADDRESS);
  dispatch.store(0, dispatchOfIR0);
  alto.cycle();
  CHECK(alto.processor().mpc(Task::EMULATOR) == (0100 | dispatchOfIR0));
}

TEST_CASE("AltoHardware built as an Alto I runs its memory references with the Alto I timing: MAR_, MD_, MAR_, MD_ run in cycles 1, 5, 6 and 10, where the Alto II XM stores in cycle 3 and runs them in cycles 1, 3, 6 and 8 (manual 2.3, simple store examples)") {
  const StoringMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  const AltoISystemType                   altoI;
  const int                               altoIISecondStore = 8;
  const int                               altoISecondStore  = 10;
  const int                               afterSecondStore  = 5;
  IOAreaFake                              devices;
  XMMainMemory                            xmMainMemory(&devices);
  AltoIMainMemory                         mainMemory(&devices);
  AltoHardware                            altoIIXM(&microcode, &constants, &xmMainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &altoI, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  for (int cycle = 0; cycle < altoIISecondStore; cycle++) {
    altoIIXM.cycle();
    alto.cycle();
  }
  CHECK(altoIIXM.processor().mpc(Task::EMULATOR) == afterSecondStore);
  CHECK(alto.processor().mpc(Task::EMULATOR) == afterSecondStore - 1);
  for (int cycle = altoIISecondStore; cycle < altoISecondStore; cycle++) {
    alto.cycle();
  }
  CHECK(alto.processor().mpc(Task::EMULATOR) == afterSecondStore);
}

TEST_CASE("AltoHardware connects a ClockStopObserver to its processor, which reports the memory wait that coincides with the cycle WRTRAM stops the system clock (manual 8.8 caveat 1)") {
  const WaitAfterWRTRAMMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake                 constants;
  IOAreaFake                                      devices;
  XMMainMemory                                    mainMemory(&devices);
  AltoHardware                                    alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  ClockStopObserverSpy                            observer;
  alto.connectClockStopObserver(&observer);
  alto.cycle();
  alto.cycle();
  alto.cycle();
  CHECK(observer.coincidences() == 1);
  CHECK(observer.address() == 2);
}

TEST_CASE("AltoHardware halts when its processor refuses a microinstruction not emulated yet: it tells why, and its clock stops at the cycles it ran before") {
  const UnemulatedF2MicroInstructionMemoryFake microcode;
  RefusingFunctionsFake                        refusing;
  const AllOnesConstantMemoryFake              constants;
  IOAreaFake                                   devices;
  XMMainMemory                                 mainMemory(&devices);
  AltoHardware                                 alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connect(Task::EMULATOR, &refusing);
  alto.cycle();
  CHECK(!alto.isHalted());
  alto.cycle();
  CHECK(alto.isHalted());
  CHECK(alto.haltReason() == "task 0 (emulator) mpc 1: F2 17 not emulated yet");
  CHECK(alto.clock()->cycles() == 1);
  alto.cycle();
  CHECK(alto.clock()->cycles() == 1);
}

TEST_CASE("AltoHardware runs the cycles it is asked to, which its clock counts") {
  const NOPMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake     constants;
  IOAreaFake                          devices;
  XMMainMemory                        mainMemory(&devices);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.run(1000);
  CHECK(alto.clock()->cycles() == 1000);
  alto.run(49019);
  CHECK(alto.clock()->cycles() == 50019);
  MESSAGE(alto.isHalted() << " " << alto.haltReason());
  alto.run(0);
  CHECK(alto.clock()->cycles() == 50019);
  CHECK(!alto.isHalted());
}

TEST_CASE("AltoHardware runs no more cycles once halted, at what is not emulated yet") {
  const UnemulatedF2MicroInstructionMemoryFake microcode;
  RefusingFunctionsFake                        refusing;
  const AllOnesConstantMemoryFake              constants;
  IOAreaFake                                   devices;
  XMMainMemory                                 mainMemory(&devices);
  AltoHardware                                 alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.connect(Task::EMULATOR, &refusing);
  alto.run(1000);
  CHECK(alto.isHalted());
  CHECK(alto.clock()->cycles() == 1);
  alto.run(1000);
  CHECK(alto.clock()->cycles() == 1);
}

TEST_CASE("AltoHardware restored from a snapshot runs on as the one saved: its processor, the Scheduler and the events waiting, and the disk, Ethernet and display controllers") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  const int                               savedCycles = 150000;
  const int                               laterCycles = 120000;
  IOAreaFake                              devices;
  XMMainMemory                            savedMemory(&devices);
  XMMainMemory                            restoredMemory(&devices);
  AltoHardware                            saved(&microcode, &constants, &savedMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardware                            restored(&microcode, &constants, &restoredMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  saved.run(savedCycles);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.clock()->cycles() == savedCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  saved.run(laterCycles);
  restored.run(laterCycles);
  CHECK(restored.clock()->cycles() == saved.clock()->cycles());
  CHECK(restored.processor().currentTask() == saved.processor().currentTask());
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}

TEST_CASE("AltoHardware restored from a snapshot with its Trident board connected runs on as the one saved: the Trident's read under way, its FIFOs, its events waiting and the words task 17B stores, and the host address its Ethernet answers with") {
  const TridentReadMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake             constants;
  const int                                   savedCycles = 270;
  const int                                   laterCycles = 230;
  IOAreaFake                                  devices;
  XMMainMemory                                savedMemory(&devices);
  XMMainMemory                                restoredMemory(&devices);
  TridentPackFake                             savedPack(TridentGeometry::T80);
  TridentPackFake                             restoredPack(TridentGeometry::T80);
  AltoHardware                                saved(&microcode, &constants, &savedMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, 0123);
  AltoHardware                                restored(&microcode, &constants, &restoredMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  for (int sector = 0; sector < 9; sector++) {
    savedPack.write(0, 0, sector, DiskRecord::HEADER, 0, 0123);
    savedPack.write(0, 0, sector, DiskRecord::HEADER, 1, 0456);
    restoredPack.write(0, 0, sector, DiskRecord::HEADER, 0, 0123);
    restoredPack.write(0, 0, sector, DiskRecord::HEADER, 1, 0456);
  }
  saved.connectTrident();
  saved.loadTridentPack(0, &savedPack);
  restored.connectTrident();
  restored.loadTridentPack(0, &restoredPack);
  saved.loadableRegisters().loadR(5, RUN_ENABLE_ON);
  saved.loadableRegisters().loadR(6, 010100);
  saved.loadableRegisters().loadR(7, 3);
  saved.loadableRegisters().loadR(010, 01000);
  saved.loadableRegisters().loadR(011, 01001);
  saved.run(savedCycles);
  REQUIRE(savedMemory.read(01000) == 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  saved.run(laterCycles);
  restored.run(laterCycles);
  CHECK(restoredMemory.read(01000) == 0123);
  CHECK(restoredMemory.read(01001) == 0456);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
}
