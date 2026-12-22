#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/PackGeometry.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "fakes/PageSinkSpy.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/TridentBoard.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "input/AltoKey.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/Alto.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <vector>


TEST_CASE("Alto is built from the PROM images, the system and the control RAM it runs, and runs the cycles it is asked to") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  Alto                       alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  alto.run(1000);
  CHECK(alto.cycles() == 1000);
  alto.run(49019);
  CHECK(alto.cycles() == 50019);
  CHECK(!alto.isHalted());
  CHECK(alto.haltReason() == "");
}

TEST_CASE("Alto halts at what its microcode asks and is not emulated yet, tells why, and runs no more cycles") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::refusing();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  RefusingFunctionsFake      refusing;
  Alto                       alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  alto.machine()->connect(Task::EMULATOR, &refusing);
  alto.run(1000);
  CHECK(alto.isHalted());
  CHECK(alto.haltReason() == "task 0 (emulator) mpc 0: F2 17 not emulated yet");
  CHECK(alto.cycles() == 0);
}

TEST_CASE("Alto wires on its backplane the Ethernet host address it is given, which RSNF reads onto BUS[8-15] (manual 3.4, 7.1)") {
  const unsigned int         busNoneRSNFLoadL = (2u << 20) | (016u << 16) | (1u << 10);
  const int                  hostAddress      = 0123;
  const unsigned short       bus              = 0177523;
  const PROMImagesFake       proms            = AltoIIPROMImagesFake::repeating(busNoneRSNFLoadL);
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  Alto                       alto(&proms, &system, &controlRAM, hostAddress, TridentBoard::NONE);
  alto.run(1);
  CHECK(alto.machine()->processor().registers().l() == bus);
}

TEST_CASE("Alto built as an Alto II XM dispatches from ACSOURCE.OLD, the 2KCTL.U3 of the Alto II 2K control board (CM-54), and not from ACSOURCE.NEW, the Alto I DP14: ACSOURCE with IR 0 ORs onto NEXT the complement of the PROM's data lines, in order, at address 377B (manual 3.4; SALTO 2kctl.u3 dxor 017), where ContrAlto 2 always loads ACSOURCE.NEW") {
  const unsigned int         acsourceToZero = (2u << 20) | (016u << 12);
  const unsigned int         dataLines      = 012;
  const int                  dispatches     = 256;
  const int                  oldDispatch    = 05;
  PROMImagesFake             proms          = AltoIIPROMImagesFake::repeating(acsourceToZero);
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  proms.erase("ACSOURCE.OLD", dispatches);
  proms.erase("ACSOURCE.NEW", dispatches);
  for (int address = 0; address < dispatches; address++) {
    proms.store("ACSOURCE.OLD", address, dataLines);
    proms.store("ACSOURCE.NEW", address, dataLines);
  }
  Alto alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  alto.run(1);
  CHECK(alto.machine()->processor().mpc(Task::EMULATOR) == oldDispatch);
}

TEST_CASE("Alto makes its main memory with its system: the Alto II XM's has the extended memory banks") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const Alto                 alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  CHECK(dynamic_cast<const XMMainMemory*>(alto.mainMemory()) != nullptr);
}

TEST_CASE("Alto reads in its I/O area the input devices its system makes: the Alto II XM's UTILIN, 177030B-177033B, reads bit 6, THE SWITCH, as 0 in its normal position (217173G sh.7, sh.15), where ContrAlto 2 reads 177777") {
  const int                  utilin = 0177030;
  const PROMImagesFake       proms  = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const Alto                 alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  for (int address = utilin; address < utilin + 4; address++) {
    CHECK(alto.mainMemory()->read(address, Task::EMULATOR, false) == 0176777);
  }
}

TEST_CASE("Alto gives its frame buffer of 606 by 808 points, all black before the display controller draws") {
  const unsigned short       allBlack = 0177777;
  const PROMImagesFake       proms    = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const Alto                 alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  CHECK(alto.frameBuffer().word(FrameBuffer::HEIGHT - 1, 0) == allBlack);
}

TEST_CASE("Alto restored from a snapshot runs on as the one saved: its main memory, its input devices and its hardware") {
  const PROMImagesFake       proms       = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const int                  savedCycles = 150000;
  const int                  laterCycles = 120000;
  const int                  kbdad       = 0177034;
  const int                  address     = 0123;
  Alto                       saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  Alto                       restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  saved.run(savedCycles);
  saved.devices()->keyDown(AltoKey::A);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.cycles() == savedCycles);
  CHECK(restored.mainMemory()->read(address, Task::EMULATOR, false) == saved.mainMemory()->read(address, Task::EMULATOR, false));
  CHECK(restored.mainMemory()->read(kbdad, Task::EMULATOR, false) == saved.mainMemory()->read(kbdad, Task::EMULATOR, false));
  saved.run(laterCycles);
  restored.run(laterCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    REQUIRE(restored.frameBuffer().word(scanline, 0) == saved.frameBuffer().word(scanline, 0));
  }
}

TEST_CASE("Alto connects a host interface to its Ethernet controller, which registers as the interface's receiver") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  PacketEncapsulationSpy     hostInterface;
  Alto                       alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  alto.connectHostInterface(&hostInterface);
  CHECK(hostInterface.hasReceiver());
}

TEST_CASE("Alto connects an Orbit board on request: the Orbit task gets its functions") {
  const PROMImagesFake         proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem         system;
  const OneKRAMConfiguration   controlRAM;
  Alto                         alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  const TaskSpecificFunctions* withoutOrbit = alto.machine()->taskSpecificFunctions(Task::ORBIT);
  alto.connectOrbit();
  CHECK(alto.machine()->taskSpecificFunctions(Task::ORBIT) != withoutOrbit);
}

static const unsigned int F1_TASK       = 2u << 16;
static const unsigned int F1_BLOCK      = 3u << 16;
static const int          KSEC_START_AT = 4;

TEST_CASE("Alto prints the sheets of its Orbit's Dover to the page sink it is given: with task 1 raising and lowering PrintRequest over and over with OrbitROSCommand, the cycle after the cold start feeds a sheet, which the sink gets when the cycle ends (Orbit guide 1.9, 3.2)") {
  const unsigned int         f1Clrstat      = 014u << 16;
  const unsigned int         f1Startf       = 017u << 16;
  const unsigned int         f2ROSCommand   = 016u << 12;
  const unsigned int         fromR5         = 5u << 27;
  const unsigned int         fromR6         = 6u << 27;
  const unsigned int         fromR7         = 7u << 27;
  const unsigned short       printers       = 4;
  const unsigned short       printRequest   = 060001;
  const unsigned short       noPrintRequest = 060000;
  const int                  emulatorTaskAt = 2;
  const int                  orbitStartAt   = 1;
  const int                  orbitLowerAt   = 060;
  const int                  ksecBlockAt    = 041;
  const int                  ksecTaskAt     = 040;
  const int                  coldStart      = 7000000;
  const int                  sheet          = 6000000;
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  MicroInstructionMemoryFake microcode;
  PageSinkSpy                sink;
  microcode.store(0, fromR5 | f1Startf | emulatorTaskAt);
  microcode.store(emulatorTaskAt, F1_TASK | emulatorTaskAt);
  microcode.store(orbitStartAt, fromR6 | f2ROSCommand | orbitLowerAt);
  microcode.store(orbitLowerAt, fromR7 | f2ROSCommand | orbitStartAt);
  microcode.store(KSEC_START_AT, f1Clrstat | ksecBlockAt);
  microcode.store(ksecBlockAt, F1_BLOCK | ksecTaskAt);
  microcode.store(ksecTaskAt, F1_TASK | ksecTaskAt);
  const PROMImagesFake proms = AltoIIPROMImagesFake::holding(microcode);
  Alto                 alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  alto.connectOrbit();
  alto.connectPageSink(&sink);
  alto.machine()->loadableRegisters().loadR(5, printers);
  alto.machine()->loadableRegisters().loadR(6, printRequest);
  alto.machine()->loadableRegisters().loadR(7, noPrintRequest);
  alto.run(coldStart);
  CHECK(sink.pages() == 0);
  alto.run(sheet);
  CHECK(sink.pages() == 1);
  CHECK(alto.haltReason() == "");
}

TEST_CASE("Alto loads a pack in a drive: KSTAT, which KSEC reads after CLRSTAT, shows drive 0 not ready, bit 10, only without the pack (manual 6.1)") {
  const unsigned int         bsKSTATLoadL = (3u << 20) | (1u << 10);
  const unsigned int         f1Clrstat    = 014u << 16;
  const unsigned short       notrdy       = 040;
  const int                  ksecReadAt   = 041;
  const int                  cycles       = 40000;
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  MicroInstructionMemoryFake microcode;
  DiskPackFake               pack;
  microcode.store(0, F1_TASK);
  microcode.store(KSEC_START_AT, f1Clrstat | ksecReadAt);
  microcode.store(ksecReadAt, bsKSTATLoadL | F1_BLOCK | ksecReadAt);
  const PROMImagesFake proms = AltoIIPROMImagesFake::holding(microcode);
  Alto                 empty(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  Alto                 loaded(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  loaded.loadPack(DiskUnit::DP0, &pack);
  empty.run(cycles);
  loaded.run(cycles);
  CHECK((empty.machine()->processor().registers().l() & notrdy)  == notrdy);
  CHECK((loaded.machine()->processor().registers().l() & notrdy) == 0);
}

TEST_CASE("Alto connects a transceiver, the tap on a cable, to its Ethernet controller, which attaches as the transceiver's observer") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  Alto                       alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  EthernetTransceiverSpy     transceiver(alto.machine()->clock());
  alto.connectTransceiver(&transceiver);
  CHECK(transceiver.hasObserver());
}

TEST_CASE("Alto built with a Trident board: the emulator's STARTF with AC0 40B wakes task 3, which never runs on an Alto without the board (Trident memo section 4)") {
  const unsigned short                    runEnableOn = 040;
  const int                               cycles      = 12;
  const TridentMicroInstructionMemoryFake microcode(F1_TASK | 3u);
  const PROMImagesFake                    proms       = AltoIIPROMImagesFake::holding(microcode);
  const AltoIIXMSystem                    system;
  const OneKRAMConfiguration              controlRAM;
  Alto                                    withTrident(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::CONNECTED);
  Alto                                    withoutTrident(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  withTrident.machine()->loadableRegisters().loadR(5, runEnableOn);
  withoutTrident.machine()->loadableRegisters().loadR(5, runEnableOn);
  withTrident.run(cycles);
  withoutTrident.run(cycles);
  CHECK(withTrident.machine()->processor().currentTask() == Task::TRIDENT_OUTPUT);
  CHECK(withoutTrident.machine()->processor().currentTask() != Task::TRIDENT_OUTPUT);
}

TEST_CASE("Alto loads a pack in a drive of its Trident board: STATUS in task 3 shows drive 0 on line and ready only with the pack (Trident memo section 4)") {
  const unsigned int                      lFromStatus       = 2u << 20 | 010u << 12 | 1u << 10 | 3u;
  const unsigned short                    notOnLineNotReady = 0006000;
  const unsigned short                    runEnableOn       = 040;
  const int                               cycles            = 12;
  const TridentMicroInstructionMemoryFake microcode(lFromStatus);
  const PROMImagesFake                    proms             = AltoIIPROMImagesFake::holding(microcode);
  const AltoIIXMSystem                    system;
  const OneKRAMConfiguration              controlRAM;
  TridentPackFake                         pack(PackGeometry::T80);
  Alto                                    empty(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::CONNECTED);
  Alto                                    loaded(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::CONNECTED);
  loaded.loadTridentPack(0, &pack);
  empty.machine()->loadableRegisters().loadR(5, runEnableOn);
  loaded.machine()->loadableRegisters().loadR(5, runEnableOn);
  empty.run(cycles);
  loaded.run(cycles);
  CHECK(empty.machine()->processor().registers().l()                         == notOnLineNotReady);
  CHECK((loaded.machine()->processor().registers().l() & notOnLineNotReady) == 0);
}

TEST_CASE("Alto connects an AudioSink to its Digital-Analog Converter: the sink hears the sample its microcode stores at 177776B, stamped with the cycle of the store") {
  const unsigned int         readR6       = 6u << 27;
  const unsigned int         readR7       = 7u << 27;
  const unsigned int         f1LoadMAR    = 1u << 16;
  const unsigned int         f2LoadMD     = 6u << 12;
  const unsigned short       dacAddress   = 0177776;
  const unsigned short       sample       = 0100000;
  const int                  waitMemory   = 020;
  const int                  storeSample  = 021;
  const int                  loop         = 022;
  const int                  cycles       = 10;
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  MicroInstructionMemoryFake microcode;
  AudioSinkSpy               sink;
  microcode.store(0, readR6 | f1LoadMAR | waitMemory);
  microcode.store(waitMemory, storeSample);
  microcode.store(storeSample, readR7 | f2LoadMD | loop);
  microcode.store(loop, loop);
  const PROMImagesFake proms = AltoIIPROMImagesFake::holding(microcode);
  Alto                 alto(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  alto.connectAudioSink(&sink);
  alto.machine()->loadableRegisters().loadR(6, dacAddress);
  alto.machine()->loadableRegisters().loadR(7, sample);
  alto.run(cycles);
  CHECK(sink.samples() == std::vector<unsigned short>({sample}));
  REQUIRE(sink.cycles().size() == 1);
  CHECK(sink.cycles().front() > 0);
  CHECK(sink.cycles().front() < cycles);
}
