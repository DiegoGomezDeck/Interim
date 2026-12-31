#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "disk/DiskFunctions.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/PackGeometry.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/AltoRig.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "fakes/PageSinkSpy.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/SeekObserverSpy.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "fakes/UTILOUTMicrocodeFake.hpp"
#include "fakes/UtilityPortDeviceSpy.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "input/KeySettling.hpp"
#include "input/Keyboard.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/Alto.hpp"
#include "trident/TridentFunctions.hpp"

#include <vector>


TEST_CASE("Alto is built from the PROM images, the system and the control RAM it runs, and runs the cycles it is asked to") {
  const AltoRig rig;
  Alto          alto = rig.alto();
  alto.run(1000);
  CHECK(alto.cycles() == 1000);
  alto.run(49019);
  CHECK(alto.cycles() == 50019);
  alto.run(0);
  CHECK(alto.cycles() == 50019);
  CHECK(!alto.isHalted());
  CHECK(alto.haltReason() == "");
}

TEST_CASE("Alto halts at what its microcode asks and is not emulated yet, tells why, and runs no more cycles") {
  const AltoRig         rig(AltoIIPROMImagesFake::refusing());
  RefusingFunctionsFake refusing;
  Alto                  alto = rig.alto();
  alto.machine()->connect(Task::EMULATOR, &refusing);
  alto.run(1000);
  CHECK(alto.isHalted());
  CHECK(alto.haltReason() == "task 0 (emulator) mpc 0: F2 17 not emulated yet");
  CHECK(alto.cycles() == 0);
}

TEST_CASE("Alto wires on its backplane the Ethernet host address it is given, which RSNF reads onto BUS[8-15] (manual 3.4, 7.1)") {
  const unsigned int   busNoneRSNFLoadL = MicroWords::bs(BusSource::NONE) | MicroWords::f1(EmulatorFunctions::RSNF) | MicroWords::LOAD_L;
  const int            hostAddress      = 0123;
  const unsigned short bus              = 0177523;
  const AltoRig        rig(AltoIIPROMImagesFake::repeating(busNoneRSNFLoadL));
  Alto                 alto             = rig.altoOnHostAddress(hostAddress);
  alto.run(1);
  CHECK(alto.machine()->processor().registers().l() == bus);
}

TEST_CASE("Alto built as an Alto II XM dispatches from ACSOURCE.OLD, the 2KCTL.U3 of the Alto II 2K control board (CM-54), and not from ACSOURCE.NEW, the Alto I DP14: ACSOURCE with IR 0 ORs onto NEXT the complement of the PROM's data lines, in order, at address 377B (manual 3.4; SALTO 2kctl.u3 dxor 017), where ContrAlto 2 always loads ACSOURCE.NEW") {
  const unsigned int acsourceToZero = MicroWords::bs(BusSource::NONE) | MicroWords::f2(EmulatorFunctions::ACSOURCE);
  const unsigned int dataLines      = 012;
  const int          dispatches     = 256;
  const int          oldDispatch    = 05;
  PROMImagesFake     proms          = AltoIIPROMImagesFake::repeating(acsourceToZero);
  proms.erase("ACSOURCE.OLD", dispatches);
  proms.erase("ACSOURCE.NEW", dispatches);
  for (int address = 0; address < dispatches; address++) {
    proms.store("ACSOURCE.OLD", address, dataLines);
    proms.store("ACSOURCE.NEW", address, dataLines);
  }
  const AltoRig rig(proms);
  Alto          alto = rig.alto();
  alto.run(1);
  CHECK(alto.machine()->processor().mpc(Task::EMULATOR) == oldDispatch);
}

TEST_CASE("Alto reads in its I/O area the input devices its system makes: the Alto II XM's UTILIN, 177030B-177033B, reads bit 6, THE SWITCH, as 0 in its normal position (217173G sh.7, sh.15), where ContrAlto 2 reads 177777") {
  const int     utilin = 0177030;
  const AltoRig rig;
  const Alto    alto   = rig.alto();
  for (int address = utilin; address < utilin + 4; address++) {
    CHECK(alto.mainMemory()->read(address, Task::EMULATOR, false) == 0176777);
  }
}

TEST_CASE("Alto gives its frame buffer of 606 by 808 points, all black before the display controller draws") {
  const unsigned short allBlack = 0177777;
  const AltoRig        rig;
  const Alto           alto     = rig.alto();
  CHECK(alto.frameBuffer().word(FrameBuffer::HEIGHT - 1, 0) == allBlack);
}

TEST_CASE("Alto runs with its paced input: a key held six fields and then let go, and a mouse move turned by its mouse hand") {
  const int            hold  = (int) KeySettling::SETTLED_CYCLES;
  const int            kbdad = 0177034;
  const AltoRig        rig;
  Alto                 alto  = rig.alto();
  const unsigned short idle  = alto.mainMemory()->read(kbdad, Task::EMULATOR, false);
  alto.input()->pacer()->keyDown(AltoKey::D);
  alto.input()->pacer()->keyUp(AltoKey::D);
  alto.input()->mouseMoved(2, 0);
  CHECK(alto.input()->mouseHand()->isMoving());
  alto.run(hold - 1);
  CHECK(alto.mainMemory()->read(kbdad, Task::EMULATOR, false) != idle);
  CHECK_FALSE(alto.input()->mouseHand()->isMoving());
  alto.run(1);
  CHECK(alto.mainMemory()->read(kbdad, Task::EMULATOR, false) == idle);
  CHECK(alto.cycles() == hold);
}

TEST_CASE("Alto restored from a snapshot runs on as the one saved: its main memory, where the word its microcode stored is and the Alto restored had none, its input devices and its hardware") {
  const unsigned int         readR6      = 6u << 27;
  const unsigned int         readR7      = 7u << 27;
  const unsigned int         f1LoadMAR   = 1u << 16;
  const unsigned int         f2LoadMD    = 6u << 12;
  const unsigned short       address     = 0123;
  const unsigned short       word        = 0171717;
  const int                  waitMemory  = 020;
  const int                  storeWord   = 021;
  const int                  loop        = 022;
  const int                  savedCycles = 150000;
  const int                  laterCycles = 120000;
  const int                  kbdad       = 0177034;
  MicroInstructionMemoryFake microcode;
  microcode.store(0, readR6 | f1LoadMAR | waitMemory);
  microcode.store(waitMemory, storeWord);
  microcode.store(storeWord, readR7 | f2LoadMD | loop);
  microcode.store(loop, loop);
  const AltoRig rig(microcode);
  Alto          saved    = rig.alto();
  Alto          restored = rig.alto();
  saved.machine()->loadableRegisters().loadR(6, address);
  saved.machine()->loadableRegisters().loadR(7, word);
  saved.run(savedCycles);
  saved.devices()->keyDown(AltoKey::A);
  REQUIRE(saved.mainMemory()->read(address, Task::EMULATOR, false)    == word);
  REQUIRE(restored.mainMemory()->read(address, Task::EMULATOR, false) == 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.cycles() == savedCycles);
  CHECK(restored.mainMemory()->read(address, Task::EMULATOR, false) == word);
  CHECK(restored.mainMemory()->read(kbdad, Task::EMULATOR, false)   == saved.mainMemory()->read(kbdad, Task::EMULATOR, false));
  saved.run(laterCycles);
  restored.run(laterCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    REQUIRE(restored.frameBuffer().word(scanline, 0) == saved.frameBuffer().word(scanline, 0));
  }
}

TEST_CASE("Alto restored from a snapshot types the rest of its pasted text, holds its keys and ends its mouse's move as the one saved") {
  const AltoRig rig;
  const int     savedCycles = 3 * (int) KeySettling::SETTLED_CYCLES + 1000;
  const int     laterCycles = (int) KeySettling::SETTLED_CYCLES;
  const int     holds       = 12;
  const int     kbdad       = 0177034;
  Alto          saved       = rig.alto();
  Alto          restored    = rig.alto();
  saved.input()->paste("Hi, Alto");
  saved.run(savedCycles);
  saved.input()->mouseMoved(-40, 30);
  saved.run(1000);
  REQUIRE(saved.input()->mouseHand()->isMoving());
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.input()->mouseHand()->isMoving());
  CHECK(restored.input()->pacer()->hasWaitingChanges() == saved.input()->pacer()->hasWaitingChanges());
  for (int hold = 0; hold < holds; hold++) {
    saved.run(laterCycles);
    restored.run(laterCycles);
    for (int word = 0; word < Keyboard::WORDS; word++) {
      CHECK(restored.mainMemory()->read(kbdad + word, Task::EMULATOR, false) == saved.mainMemory()->read(kbdad + word, Task::EMULATOR, false));
    }
    CHECK(SnapshotCopy::savesTheSame(saved, restored));
  }
  CHECK_FALSE(restored.input()->mouseHand()->isMoving());
}

TEST_CASE("Alto connects a host interface to its Ethernet controller, which registers as the interface's receiver") {
  const AltoRig          rig;
  PacketEncapsulationSpy hostInterface;
  Alto                   alto = rig.alto();
  alto.connectHostInterface(&hostInterface);
  CHECK(hostInterface.hasReceiver());
}

TEST_CASE("Alto runs with the Orbit board only when it is given one") {
  const AltoRig rig;
  Alto          standard  = rig.alto();
  Alto          withOrbit = rig.altoWithOrbit();
  CHECK(standard.machine()->lacksBoardOf(Task::ORBIT));
  CHECK_FALSE(withOrbit.machine()->lacksBoardOf(Task::ORBIT));
}

static const unsigned int F1_TASK       = MicroWords::f1(SpecialFunction1::TASK);
static const unsigned int F1_BLOCK      = MicroWords::f1(SpecialFunction1::BLOCK);
static const int          KSEC_START_AT = 4;

TEST_CASE("Alto prints the sheets of its Orbit's Dover to the page sink it is given: with task 1 raising and lowering PrintRequest over and over with OrbitROSCommand, the cycle after the cold start feeds a sheet, which the sink gets when the cycle ends (Orbit guide 1.9, 3.2)") {
  const unsigned int         f1Clrstat      = MicroWords::f1(DiskFunctions::CLRSTAT);
  const unsigned int         f1Startf       = MicroWords::f1(EmulatorFunctions::STARTF);
  const unsigned int         f2ROSCommand   = MicroWords::f2(OrbitFunctions::ORBITROSCMD);
  const unsigned int         fromR5         = MicroWords::rsel(5);
  const unsigned int         fromR6         = MicroWords::rsel(6);
  const unsigned int         fromR7         = MicroWords::rsel(7);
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
  MicroInstructionMemoryFake microcode;
  PageSinkSpy                sink;
  microcode.store(0, fromR5 | f1Startf | emulatorTaskAt);
  microcode.store(emulatorTaskAt, F1_TASK | emulatorTaskAt);
  microcode.store(orbitStartAt, fromR6 | f2ROSCommand | orbitLowerAt);
  microcode.store(orbitLowerAt, fromR7 | f2ROSCommand | orbitStartAt);
  microcode.store(KSEC_START_AT, f1Clrstat | ksecBlockAt);
  microcode.store(ksecBlockAt, F1_BLOCK | ksecTaskAt);
  microcode.store(ksecTaskAt, F1_TASK | ksecTaskAt);
  const AltoRig rig(microcode);
  Alto          alto = rig.altoWithOrbit();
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

TEST_CASE("Alto tells the observer of its seeks that KSEC's STROBE moves the heads of drive 0 to the cylinder in KDATA[4-12] (manual 6.1)") {
  const unsigned int         fromR5     = MicroWords::rsel(5);
  const unsigned int         fromR6     = MicroWords::rsel(6);
  const unsigned int         loadKDATA  = MicroWords::f1(DiskFunctions::LOAD_KDATA);
  const unsigned int         loadKCOMM  = MicroWords::f1(DiskFunctions::LOAD_KCOMM);
  const unsigned int         strobe     = MicroWords::f1(DiskFunctions::STROBE);
  const unsigned short       cylinder4  = 4 << 3;
  const unsigned short       sendadr    = 02000;
  const int                  commandAt  = 041;
  const int                  strobeAt   = 042;
  const int                  ksecTaskAt = 043;
  const int                  cycles     = 100;
  MicroInstructionMemoryFake microcode;
  DiskPackFake               pack;
  SeekObserverSpy            observer;
  microcode.store(0, F1_TASK);
  microcode.store(KSEC_START_AT, fromR5 | loadKDATA | commandAt);
  microcode.store(commandAt, fromR6 | loadKCOMM | strobeAt);
  microcode.store(strobeAt, strobe | ksecTaskAt);
  microcode.store(ksecTaskAt, F1_BLOCK | ksecTaskAt);
  const AltoRig rig(microcode);
  Alto          alto = rig.alto();
  alto.connectSeekObserver(&observer);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.machine()->loadableRegisters().loadR(5, cylinder4);
  alto.machine()->loadableRegisters().loadR(6, sendadr);
  alto.run(cycles);
  REQUIRE(observer.seeks.size() == 1);
  CHECK(observer.seeks[0].unit == DiskUnit::DP0);
  CHECK(observer.seeks[0].from == 0);
  CHECK(observer.seeks[0].to   == 4);
}

TEST_CASE("Alto loads a pack in a drive: KSTAT, which KSEC reads after CLRSTAT, shows drive 0 not ready, bit 10, only without the pack (manual 6.1)") {
  const unsigned int         bsKSTATLoadL = MicroWords::bs(DiskFunctions::READ_KSTAT) | MicroWords::LOAD_L;
  const unsigned int         f1Clrstat    = MicroWords::f1(DiskFunctions::CLRSTAT);
  const unsigned short       notrdy       = 040;
  const int                  ksecReadAt   = 041;
  const int                  cycles       = 40000;
  MicroInstructionMemoryFake microcode;
  DiskPackFake               pack;
  microcode.store(0, F1_TASK);
  microcode.store(KSEC_START_AT, f1Clrstat | ksecReadAt);
  microcode.store(ksecReadAt, bsKSTATLoadL | F1_BLOCK | ksecReadAt);
  const AltoRig rig(microcode);
  Alto          empty  = rig.alto();
  Alto          loaded = rig.alto();
  loaded.loadPack(DiskUnit::DP0, &pack);
  empty.run(cycles);
  loaded.run(cycles);
  CHECK((empty.machine()->processor().registers().l() & notrdy)  == notrdy);
  CHECK((loaded.machine()->processor().registers().l() & notrdy) == 0);
}

TEST_CASE("Alto connects a transceiver, the tap on a cable, to its Ethernet controller, which attaches as the transceiver's observer") {
  const AltoRig          rig;
  Alto                   alto = rig.alto();
  EthernetTransceiverSpy transceiver(alto.machine()->clock());
  alto.plugInto(&transceiver);
  CHECK(transceiver.hasObserver());
}

TEST_CASE("Alto built with a Trident board: the emulator's STARTF with AC0 40B wakes task 3, which never runs on an Alto without the board (Trident memo section 4)") {
  const unsigned short                    runEnableOn    = 040;
  const int                               cycles         = 12;
  const TridentMicroInstructionMemoryFake microcode(F1_TASK | 3u);
  const AltoRig                           rig(microcode);
  Alto                                    withTrident    = rig.altoWithTrident();
  Alto                                    withoutTrident = rig.alto();
  withTrident.machine()->loadableRegisters().loadR(5, runEnableOn);
  withoutTrident.machine()->loadableRegisters().loadR(5, runEnableOn);
  withTrident.run(cycles);
  withoutTrident.run(cycles);
  CHECK(withTrident.machine()->processor().currentTask() == Task::TRIDENT_OUTPUT);
  CHECK(withoutTrident.machine()->processor().currentTask() != Task::TRIDENT_OUTPUT);
  CHECK_FALSE(withoutTrident.isHalted());
}

TEST_CASE("Alto loads a pack in a drive of its Trident board: STATUS in task 3 shows drive 0 on line and ready only with the pack (Trident memo section 4)") {
  const unsigned int                      lFromStatus       = MicroWords::bs(BusSource::NONE) | MicroWords::f2(TridentFunctions::STATUS) | MicroWords::LOAD_L | MicroWords::next(3);
  const unsigned short                    notOnLineNotReady = 0006000;
  const unsigned short                    runEnableOn       = 040;
  const int                               cycles            = 12;
  const TridentMicroInstructionMemoryFake microcode(lFromStatus);
  const AltoRig                           rig(microcode);
  TridentPackFake                         pack(PackGeometry::T80);
  Alto                                    empty             = rig.altoWithTrident();
  Alto                                    loaded            = rig.altoWithTrident();
  loaded.loadTridentPack(0, &pack);
  empty.machine()->loadableRegisters().loadR(5, runEnableOn);
  loaded.machine()->loadableRegisters().loadR(5, runEnableOn);
  empty.run(cycles);
  loaded.run(cycles);
  CHECK(empty.machine()->processor().registers().l()                         == notOnLineNotReady);
  CHECK((loaded.machine()->processor().registers().l() & notOnLineNotReady) == 0);
}

TEST_CASE("Alto connects an AudioSink to its Digital-Analog Converter: the sink hears the sample its microcode stores at 177776B, stamped with the cycle of the store") {
  const unsigned int         readR6      = MicroWords::rsel(6);
  const unsigned int         readR7      = MicroWords::rsel(7);
  const unsigned int         f1LoadMAR   = MicroWords::f1(SpecialFunction1::LOAD_MAR);
  const unsigned int         f2LoadMD    = MicroWords::f2(SpecialFunction2::LOAD_MD);
  const unsigned short       dacAddress  = 0177776;
  const unsigned short       sample      = 0100000;
  const int                  waitMemory  = 020;
  const int                  storeSample = 021;
  const int                  loop        = 022;
  const int                  cycles      = 10;
  MicroInstructionMemoryFake microcode;
  AudioSinkSpy               sink;
  microcode.store(0, readR6 | f1LoadMAR | waitMemory);
  microcode.store(waitMemory, storeSample);
  microcode.store(storeSample, readR7 | f2LoadMD | loop);
  microcode.store(loop, loop);
  const AltoRig rig(microcode);
  Alto          alto = rig.alto();
  alto.connectAudioSink(&sink);
  alto.machine()->loadableRegisters().loadR(6, dacAddress);
  alto.machine()->loadableRegisters().loadR(7, sample);
  alto.run(cycles);
  CHECK(sink.samples() == std::vector<unsigned short>({sample}));
  REQUIRE(sink.cycles().size() == 1);
  CHECK(sink.cycles().front() > 0);
  CHECK(sink.cycles().front() < cycles);
}

TEST_CASE("Alto plugs a device into its utility port: the device gets the word its microcode stores at 177016B, stamped with the cycle of the store (manual 5.4)") {
  const unsigned short       word = 0000100;
  const UTILOUTMicrocodeFake microcode;
  UtilityPortDeviceSpy       device;
  const AltoRig              rig(microcode);
  Alto                       alto = rig.alto();
  alto.plugIntoUtilityPort(&device);
  UTILOUTMicrocodeFake::storeAtUTILOUT(alto.machine(), word);
  CHECK(device.words() == std::vector<unsigned short>({word}));
  REQUIRE(device.cycles().size() == 1);
  CHECK(device.cycles().front() > 0);
  CHECK(device.cycles().front() < UTILOUTMicrocodeFake::CYCLES);
}
