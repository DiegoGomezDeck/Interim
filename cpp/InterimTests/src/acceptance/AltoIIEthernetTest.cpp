#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetHubPort.hpp"
#include "fakes/EthernetStationFake.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "cpu/PROMImages.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool           WITHOUT_PROMS            = !AltoIIPROMs::present();
static const int            BOOT_CYCLES              = 200000;
static const int            RECEIVER_STARTED_CYCLES  = 1000;
static const int            BOOT_PACKET_ON_CABLE     = 35;
static const unsigned short BREATH_OF_LIFE           = 0602;
static const unsigned short TO_BOOT_FROM_HOST_1      = 0177401;
static const unsigned short TO_BOOT_FROM_HOST_2      = 0177402;
static const int            EBLOC                    = 0601;
static const int            EPLOC                    = 0600;
static const int            ELLOC                    = 0603;
static const int            EICLOC                   = 0604;
static const int            EOCLOC                   = 0606;
static const int            EOPLOC                   = 0607;
static const unsigned short INPUT_DONE_GOOD_STATUS   = 0000377;
static const unsigned short OUTPUT_DONE_GOOD_STATUS  = 0000777;
static const unsigned short RESET_COMMAND_STATUS     = 0002771;
static const unsigned short RESET_INTERFACE          = 3;
static const unsigned short START_TRANSMITTER        = 1;
static const unsigned short LDA_0                    = 020000;
static const unsigned short STA_0                    = 040000;
static const unsigned short INDIRECT                 = 002000;
static const unsigned short SIO                      = 061004;
static const unsigned short SIT                      = 061007;
static const unsigned short RCLK                     = 061003;
static const unsigned short LDA_2                    = 030000;
static const unsigned short AND_2_1_SNR              = 0147405;
static const unsigned short AND_2_1_SZR              = 0147404;
static const unsigned short AND_2_0                  = 0143400;
static const unsigned short JMP_BACK_2               = 000776;
static const unsigned short R37_BIT_13               = 4;
static const unsigned short JMP_TO_ITSELF            = 000400;
static const int            CONSTANTS                = 040;
static const int            PACKET_TO_SEND           = 0100;
static const unsigned short ZEROED_LOAD              = 0;
static const unsigned short NO_INPUT_BUFFER          = 0;
static const unsigned short STOPPED_CLOCK            = 0;
static const unsigned short CLOCK_OF_RANDOM_077      = 0374;
static const unsigned short LOAD_OF_7_TICKS          = 07;
static const unsigned short INPUT_BUFFER_WORDS       = 0100;
static const unsigned short SIO_AC0_0_TO_7           = 0077400;
static const unsigned short LOAD_AFTER_ONE_COLLISION = 3;

class AltoIIOnEthernet {
private:
  Alto            _alto;
  EthernetHubPort _port;

public:
  AltoIIOnEthernet(const PROMImages* proms, EthernetHub* hub) :
  AltoIIOnEthernet(proms, hub, AltoHardware::DEFAULT_HOST_ADDRESS)
  {
  }

  AltoIIOnEthernet(const PROMImages* proms, EthernetHub* hub, int hostAddress) :
  _alto(proms, &ALTO_II_XM, &ONE_K_RAM, hostAddress, TridentBoard::NONE, OrbitBoard::NONE),
  _port(hub)
  {
    _alto.connectTransceiver(&_port);
    _alto.devices()->keyDown(AltoKey::BS);
  }

  EthernetHubPort* port() {
    return &_port;
  }

  const MainMemory& memory() const {
    return *_alto.mainMemory();
  }

  void cycle() {
    _alto.machine()->cycle();
  }
};

class BreathOfLifeProgram {
private:
  std::vector<unsigned short> _words;

  void at(int address, unsigned short word) {
    if (_words.size() <= (size_t) address) {
      _words.resize((size_t) address + 1, 0);
    }
    _words[(size_t) address] = word;
  }

public:
  explicit BreathOfLifeProgram(unsigned short destinationAndSource) :
  _words()
  {
    at(1, destinationAndSource);
    at(2, BREATH_OF_LIFE);
  }

  void code(const std::vector<unsigned short>& instructions) {
    const int start = 3;
    for (size_t index = 0; index < instructions.size(); index++) {
      at(start + (int) index, instructions[index]);
    }
  }

  void data(int address, const std::vector<unsigned short>& words) {
    for (size_t index = 0; index < words.size(); index++) {
      at(address + (int) index, words[index]);
    }
  }

  std::vector<unsigned short> words() const {
    return std::vector<unsigned short>(_words.begin() + 1, _words.end());
  }
};

static std::vector<unsigned short> readMemory(const MainMemory& memory, int first, size_t count) {
  std::vector<unsigned short> words;
  for (size_t index = 0; index < count; index++) {
    words.push_back(memory.read(first + (int) index, Task::EMULATOR, false));
  }
  return words;
}

static BreathOfLifeProgram looping(unsigned short destinationAndSource, unsigned short mark) {
  BreathOfLifeProgram program(destinationAndSource);
  program.code({JMP_TO_ITSELF, mark});
  return program;
}

static BreathOfLifeProgram resetting() {
  const int           resetInterface = CONSTANTS;
  BreathOfLifeProgram program(TO_BOOT_FROM_HOST_1);
  program.code({
    (unsigned short) (LDA_0 | resetInterface),
    SIO,
    JMP_TO_ITSELF
  });
  program.data(CONSTANTS, {RESET_INTERFACE});
  return program;
}

static BreathOfLifeProgram startingAndResetting(const std::vector<unsigned short>& packetToSend, unsigned short clock, unsigned short load) {
  const int           zero             = CONSTANTS;
  const int           startTransmitter = CONSTANTS + 1;
  const int           elloc            = CONSTANTS + 2;
  const int           eicloc           = CONSTANTS + 3;
  const int           ebloc            = CONSTANTS + 4;
  const int           eocloc           = CONSTANTS + 5;
  const int           eoploc           = CONSTANTS + 6;
  const int           packetLength     = CONSTANTS + 7;
  const int           packetAddress    = CONSTANTS + 8;
  const int           loadValue        = CONSTANTS + 9;
  const int           resetInterface   = CONSTANTS + 10;
  const int           clockValue       = CONSTANTS + 11;
  BreathOfLifeProgram program(TO_BOOT_FROM_HOST_1);
  program.code({
    (unsigned short) (LDA_0 | clockValue),
    SIT,
    (unsigned short) (LDA_0 | loadValue),
    (unsigned short) (STA_0 | INDIRECT | elloc),
    (unsigned short) (LDA_0 | zero),
    (unsigned short) (STA_0 | INDIRECT | eicloc),
    (unsigned short) (STA_0 | INDIRECT | ebloc),
    (unsigned short) (LDA_0 | packetLength),
    (unsigned short) (STA_0 | INDIRECT | eocloc),
    (unsigned short) (LDA_0 | packetAddress),
    (unsigned short) (STA_0 | INDIRECT | eoploc),
    (unsigned short) (LDA_0 | startTransmitter),
    SIO,
    (unsigned short) (LDA_0 | resetInterface),
    SIO,
    JMP_TO_ITSELF
  });
  program.data(CONSTANTS, {0, START_TRANSMITTER, ELLOC, EICLOC, EBLOC, EOCLOC, EOPLOC,
                           (unsigned short) packetToSend.size(), PACKET_TO_SEND, load, RESET_INTERFACE, clock});
  program.data(PACKET_TO_SEND, packetToSend);
  return program;
}

static BreathOfLifeProgram startingTransmitter(const std::vector<unsigned short>& prologue, const std::vector<unsigned short>& packetToSend, unsigned short clock, unsigned short load, unsigned short inputBufferCount) {
  const int                   zero             = CONSTANTS;
  const int                   startTransmitter = CONSTANTS + 1;
  const int                   elloc            = CONSTANTS + 2;
  const int                   eicloc           = CONSTANTS + 3;
  const int                   ebloc            = CONSTANTS + 4;
  const int                   eocloc           = CONSTANTS + 5;
  const int                   eoploc           = CONSTANTS + 6;
  const int                   packetLength     = CONSTANTS + 7;
  const int                   packetAddress    = CONSTANTS + 8;
  const int                   loadValue        = CONSTANTS + 9;
  const int                   inputCountValue  = CONSTANTS + 10;
  BreathOfLifeProgram         program(TO_BOOT_FROM_HOST_1);
  std::vector<unsigned short> code             = prologue;
  code.insert(code.end(), {
    (unsigned short) (LDA_0 | loadValue),
    (unsigned short) (STA_0 | INDIRECT | elloc),
    (unsigned short) (LDA_0 | inputCountValue),
    (unsigned short) (STA_0 | INDIRECT | eicloc),
    (unsigned short) (LDA_0 | zero),
    (unsigned short) (STA_0 | INDIRECT | ebloc),
    (unsigned short) (LDA_0 | packetLength),
    (unsigned short) (STA_0 | INDIRECT | eocloc),
    (unsigned short) (LDA_0 | packetAddress),
    (unsigned short) (STA_0 | INDIRECT | eoploc),
    (unsigned short) (LDA_0 | startTransmitter),
    SIO,
    JMP_TO_ITSELF
  });
  program.code(code);
  program.data(CONSTANTS, {0, START_TRANSMITTER, ELLOC, EICLOC, EBLOC, EOCLOC, EOPLOC,
                           (unsigned short) packetToSend.size(), PACKET_TO_SEND, load, inputBufferCount, clock});
  program.data(PACKET_TO_SEND, packetToSend);
  return program;
}

static BreathOfLifeProgram sendingFromItsHostAddress(const std::vector<unsigned short>& packetToSend) {
  const int           zero          = CONSTANTS;
  const int           r37Bit13      = CONSTANTS + 12;
  BreathOfLifeProgram program       = startingTransmitter({
    (unsigned short) (LDA_2 | r37Bit13),
    RCLK,
    AND_2_1_SNR,
    JMP_BACK_2,
    RCLK,
    AND_2_1_SZR,
    JMP_BACK_2,
    (unsigned short) (LDA_0 | zero),
    SIO,
    (unsigned short) (STA_0 | PACKET_TO_SEND),
    AND_2_0,
    SIT
  }, packetToSend, STOPPED_CLOCK, ZEROED_LOAD, NO_INPUT_BUFFER);
  program.data(r37Bit13, {R37_BIT_13});
  return program;
}

static BreathOfLifeProgram sending(const std::vector<unsigned short>& packetToSend, unsigned short clock, unsigned short load, unsigned short inputBufferCount) {
  const int clockValue = CONSTANTS + 11;
  return startingTransmitter({(unsigned short) (LDA_0 | clockValue), SIT}, packetToSend, clock, load, inputBufferCount);
}

TEST_CASE("Alto II Ethernet boot: with <BS> down, the microcode reads the Breath-of-Life packet a host interface delivers once it has started the receiver, destination 377B and 602B in its second word, into locations 1 on, and posts input done with good status in EPLOC (manual 3.3, 7.1)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned short mark = 0135246;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  EthernetHub          hub;
  EthernetStationFake  bootServer(&hub);
  AltoIIOnEthernet     alto(&proms, &hub);
  BreathOfLifeProgram  program = looping(TO_BOOT_FROM_HOST_1, mark);
  hub.plug(bootServer.port());
  hub.plug(alto.port());
  for (int cycle = 0; cycle < RECEIVER_STARTED_CYCLES; cycle++) {
    alto.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  bootServer.send(program.words());
  for (int cycle = 0; cycle < BOOT_CYCLES; cycle++) {
    alto.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  CHECK(readMemory(alto.memory(), 1, program.words().size()) == program.words());
  CHECK(alto.memory().read(EPLOC, Task::EMULATOR, false) == INPUT_DONE_GOOD_STATUS);
}

TEST_CASE("Alto II Ethernet reset: a program the Alto Ethernet-boots issues SIO with 3 in AC0, and the Ethernet microcode posts abort, 5, with the hardware status of the time of the reset, 371B, ICMD and OCMD low true in bits 13 and 14, in EPLOC (manual 7.1, 7.3 EPFCT; AltoIICode3.mu ERBRES, EPOST; EDP's reset test looks for 2771)" * doctest::skip(WITHOUT_PROMS)) {
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  EthernetHub          hub;
  EthernetStationFake  bootServer(&hub);
  AltoIIOnEthernet     alto(&proms, &hub);
  BreathOfLifeProgram  program = resetting();
  hub.plug(bootServer.port());
  hub.plug(alto.port());
  for (int cycle = 0; cycle < RECEIVER_STARTED_CYCLES; cycle++) {
    alto.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  bootServer.send(program.words());
  for (int cycle = 0; cycle < BOOT_CYCLES; cycle++) {
    alto.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  CHECK(alto.memory().read(EPLOC, Task::EMULATOR, false) == RESET_COMMAND_STATUS);
}

static void checkTransmitsTheBreathOfLifePacketItPointsEOPLOCAt(unsigned short clock, unsigned short load, unsigned short inputBufferCount) {
  const unsigned short mark = 0135246;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  EthernetHub          hub;
  EthernetStationFake  bootServer(&hub);
  AltoIIOnEthernet     sender(&proms, &hub);
  AltoIIOnEthernet     receiver(&proms, &hub);
  BreathOfLifeProgram  packetToSend = looping(TO_BOOT_FROM_HOST_2, mark);
  BreathOfLifeProgram  program      = sending(packetToSend.words(), clock, load, inputBufferCount);
  hub.plug(bootServer.port());
  hub.plug(sender.port());
  for (int cycle = 0; cycle < RECEIVER_STARTED_CYCLES; cycle++) {
    sender.cycle();
    receiver.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  bootServer.send(program.words());
  for (int cycle = 0; cycle < BOOT_PACKET_ON_CABLE; cycle++) {
    sender.cycle();
    receiver.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  hub.plug(receiver.port());
  for (int cycle = 0; cycle < BOOT_CYCLES; cycle++) {
    sender.cycle();
    receiver.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  CHECK(sender.memory().read(EPLOC, Task::EMULATOR, false) == OUTPUT_DONE_GOOD_STATUS);
  REQUIRE(bootServer.received().size() == 1);
  CHECK(bootServer.received()[0] == packetToSend.words());
  CHECK(readMemory(receiver.memory(), 1, packetToSend.words().size()) == packetToSend.words());
  CHECK(receiver.memory().read(EPLOC, Task::EMULATOR, false) == INPUT_DONE_GOOD_STATUS);
}

TEST_CASE("Two Alto IIs on an EthernetHub: a program the first one Ethernet-boots, from a packet sent once its receiver is started, starts its transmitter with SIO, and the Ethernet microcode sends the Breath-of-Life packet it points EOPLOC at, which the second one Ethernet-boots from (manual 3.3, 7.1)" * doctest::skip(WITHOUT_PROMS)) {
  checkTransmitsTheBreathOfLifePacketItPointsEOPLOCAt(STOPPED_CLOCK, ZEROED_LOAD, NO_INPUT_BUFFER);
}

TEST_CASE("Two Alto IIs on an EthernetHub: with a load of 7 in ELLOC, the clock R37 at 374B (SIT), and no input buffer, EICLOC zero, the Ethernet microcode counts the random interval, R37[6-13] AND ELLOC = 7, down, one tick each MRT wakeup after EWFCT, then sends the packet and posts output done (manual 7.1, 7.2, 7.3 EWFCT and EBFCT; AltoIICode3.mu EOREST, EORST2, EOINPN, EOCDWT)" * doctest::skip(WITHOUT_PROMS)) {
  checkTransmitsTheBreathOfLifePacketItPointsEOPLOCAt(CLOCK_OF_RANDOM_077, LOAD_OF_7_TICKS, NO_INPUT_BUFFER);
}

TEST_CASE("Two Alto IIs on an EthernetHub: with a load of 7 in ELLOC, the clock R37 at 374B (SIT), and an input buffer, EICLOC not zero, the Ethernet microcode counts the random interval, R37[6-13] AND ELLOC = 7, down with the receiver on under the transmitter, one tick each MRT wakeup after EWFCT, then sends the packet and posts output done (manual 7.1, 7.2, 7.3 EWFCT and EBFCT; AltoIICode3.mu EOREST, EORST2, EOINPR, EOCDWT)" * doctest::skip(WITHOUT_PROMS)) {
  checkTransmitsTheBreathOfLifePacketItPointsEOPLOCAt(CLOCK_OF_RANDOM_077, LOAD_OF_7_TICKS, INPUT_BUFFER_WORDS);
}

TEST_CASE("Alto II Ethernet reset during the countdown: a program the Alto Ethernet-boots starts its transmitter with a load of 7 in ELLOC and the clock R37 at 374B, then at once issues SIO with 3 in AC0, and the Ethernet microcode, woken by the reset command while its countdown wakeup is set, leaves the countdown wait loop and posts abort with the reset command's hardware status, 2771B, in EPLOC, sending nothing (manual 7.3 EWFCT, EBFCT; AltoIICode3.mu EOCDWT, EOCDRS, EPOST; Ethernet schematic 216323E sheets 12 and 19)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned short mark = 0135246;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  EthernetHub          hub;
  EthernetStationFake  bootServer(&hub);
  AltoIIOnEthernet     alto(&proms, &hub);
  BreathOfLifeProgram  packetToSend = looping(TO_BOOT_FROM_HOST_2, mark);
  BreathOfLifeProgram  program      = startingAndResetting(packetToSend.words(), CLOCK_OF_RANDOM_077, LOAD_OF_7_TICKS);
  hub.plug(bootServer.port());
  hub.plug(alto.port());
  for (int cycle = 0; cycle < RECEIVER_STARTED_CYCLES; cycle++) {
    alto.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  bootServer.send(program.words());
  for (int cycle = 0; cycle < BOOT_CYCLES; cycle++) {
    alto.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  CHECK(alto.memory().read(EPLOC, Task::EMULATOR, false) == RESET_COMMAND_STATUS);
  CHECK(bootServer.received().empty());
}

TEST_CASE("Two Alto IIs on an EthernetHub that Ethernet-boot from the same packet start their transmitters in the same microcycle and collide: COLL wakes each one's Ethernet microcode, whose EBFCT branches to EODCOL or EOECOL, EPFCT and EOREST, which shifts a one into ELLOC and counts down R37 AND ELLOC, an interval that differs as each program, once R37[13] has just turned zero, ORs its host address's bit 13 into R37 with SIT (42B: 0, 46B: 1); the one with the longer interval waits for the other's 95-word packet to pass, the FIFO refilled a word at a time, and both packets reach the boot server whole, each Alto posting output done with ELLOC 3, one collision (manual 7.1 EPLOC and ELLOC, 7.2 carrier and collisions, 7.3 retransmission interval; AltoIICode3.mu EODCOL, EOECOL, EOREST, EORST2)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned short mark          = 0135246;
  const int            firstAddress  = 042;
  const int            secondAddress = 046;
  const int            dataWords     = 64;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  EthernetHub          hub;
  EthernetStationFake  bootServer(&hub);
  AltoIIOnEthernet     first(&proms, &hub, firstAddress);
  AltoIIOnEthernet     second(&proms, &hub, secondAddress);
  BreathOfLifeProgram  packetToSend = looping(TO_BOOT_FROM_HOST_2, mark);
  packetToSend.data(CONSTANTS, std::vector<unsigned short>((size_t) dataWords, mark));
  BreathOfLifeProgram  program      = sendingFromItsHostAddress(packetToSend.words());
  hub.plug(bootServer.port());
  hub.plug(first.port());
  hub.plug(second.port());
  for (int cycle = 0; cycle < RECEIVER_STARTED_CYCLES; cycle++) {
    first.cycle();
    second.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  bootServer.send(program.words());
  for (int cycle = 0; cycle < BOOT_CYCLES; cycle++) {
    first.cycle();
    second.cycle();
    bootServer.cycle();
    hub.cycle();
  }
  std::vector<unsigned short> fromFirst  = packetToSend.words();
  std::vector<unsigned short> fromSecond = packetToSend.words();
  fromFirst[0]                           = SIO_AC0_0_TO_7 | firstAddress;
  fromSecond[0]                          = SIO_AC0_0_TO_7 | secondAddress;
  CHECK(first.memory().read(ELLOC, Task::EMULATOR, false) == LOAD_AFTER_ONE_COLLISION);
  CHECK(second.memory().read(ELLOC, Task::EMULATOR, false) == LOAD_AFTER_ONE_COLLISION);
  CHECK(first.memory().read(EPLOC, Task::EMULATOR, false) == OUTPUT_DONE_GOOD_STATUS);
  CHECK(second.memory().read(EPLOC, Task::EMULATOR, false) == OUTPUT_DONE_GOOD_STATUS);
  REQUIRE(bootServer.received().size() == 2);
  CHECK(((bootServer.received()[0] == fromFirst && bootServer.received()[1] == fromSecond) || (bootServer.received()[0] == fromSecond && bootServer.received()[1] == fromFirst)));
}

class CableOutcome {
public:
  const std::vector<unsigned short>              firstMemory;
  const std::vector<unsigned short>              secondMemory;
  const std::vector<std::vector<unsigned short>> received;

  CableOutcome(const std::vector<unsigned short>& firstMemoryAtTheEnd, const std::vector<unsigned short>& secondMemoryAtTheEnd, const std::vector<std::vector<unsigned short>>& receivedByTheServer) :
    firstMemory(firstMemoryAtTheEnd),
    secondMemory(secondMemoryAtTheEnd),
    received(receivedByTheServer)
  {
  }
};

static const size_t MAIN_MEMORY_WORDS = 0200000;

static void cycleInTurns(AltoIIOnEthernet* first, AltoIIOnEthernet* second, bool firstTakesTheFirstTurn) {
  if (firstTakesTheFirstTurn) {
    first->cycle();
    second->cycle();
  } else {
    second->cycle();
    first->cycle();
  }
}

static CableOutcome collideTakingTurns(bool firstTakesTheFirstTurn) {
  const unsigned short mark          = 0135246;
  const int            firstAddress  = 042;
  const int            secondAddress = 046;
  const int            dataWords     = 64;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  EthernetHub          hub;
  EthernetStationFake  bootServer(&hub);
  AltoIIOnEthernet     first(&proms, &hub, firstAddress);
  AltoIIOnEthernet     second(&proms, &hub, secondAddress);
  BreathOfLifeProgram  packetToSend = looping(TO_BOOT_FROM_HOST_2, mark);
  packetToSend.data(CONSTANTS, std::vector<unsigned short>((size_t) dataWords, mark));
  BreathOfLifeProgram  program      = sendingFromItsHostAddress(packetToSend.words());
  hub.plug(bootServer.port());
  hub.plug(first.port());
  hub.plug(second.port());
  for (int cycle = 0; cycle < RECEIVER_STARTED_CYCLES; cycle++) {
    cycleInTurns(&first, &second, firstTakesTheFirstTurn);
    bootServer.cycle();
    hub.cycle();
  }
  bootServer.send(program.words());
  for (int cycle = 0; cycle < BOOT_CYCLES; cycle++) {
    cycleInTurns(&first, &second, firstTakesTheFirstTurn);
    bootServer.cycle();
    hub.cycle();
  }
  return CableOutcome(readMemory(first.memory(), 0, MAIN_MEMORY_WORDS), readMemory(second.memory(), 0, MAIN_MEMORY_WORDS), bootServer.received());
}

TEST_CASE("Two Alto IIs on an EthernetHub that take turns of one microcycle end the same whichever takes the first turn: both Ethernet-boot from one packet, collide and retransmit, and their memories and the packets the boot server receives are the same, word for word, in either order, so a room's cable lane is a reference whatever the order of its machines (rooms plan C2, Kent review D3)" * doctest::skip(WITHOUT_PROMS)) {
  const CableOutcome firstFirst  = collideTakingTurns(true);
  const CableOutcome secondFirst = collideTakingTurns(false);
  REQUIRE(firstFirst.received.size() == 2);
  CHECK(firstFirst.firstMemory == secondFirst.firstMemory);
  CHECK(firstFirst.secondMemory == secondFirst.secondMemory);
  CHECK(firstFirst.received == secondFirst.received);
}

TEST_SUITE_END();
