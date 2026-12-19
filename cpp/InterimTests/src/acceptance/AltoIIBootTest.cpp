#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Processor.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoIIXMSystemType.hpp"

#include <map>
#include <stdexcept>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_PROMS     = !AltoIIPROMs::present();
static const int  TRUE_MEMORY_WORDS = 0177000;

TEST_CASE("Alto II boot with no device wakeups: within 100000 microcycles from reset the emulator task's NOVEM (AltoIICode3.mu) has stored, through Q0 to Q6, the boot disk command block at 1: 1 at 1 and at 2, the command TOTUWC, 44000, at 3, header and label to 402, data to 1, the Ethernet input buffer, 400 words at 1, in EICLOC and EIPLOC (604B, 605B), and the block's address 1 in KBLK (521B, KBLKADR in AltoConsts23.mu), and nothing else, and the emulator loops on location 1, whose 1 is JMP 1, with no other task run" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles        = 100000;
  const int                 loopingCycles = 50000;
  const int                 pc            = 6;
  const int                 bootLoop      = 1;
  const std::map<int, int>  stored        = { { 1, 1 }, { 2, 1 }, { 3, 044000 }, { 4, 0402 }, { 5, 0402 }, { 6, 1 }, { 0521, 1 }, { 0604, 0400 }, { 0605, 1 } };
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  XMMainMemory              mainMemory(&devices);
  Processor                 processor(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM);
  std::map<int, int>        nonZero;
  int                       cyclesAway    = 0;
  int                       otherTasks    = 0;
  processor.configureDispatchPROM(dispatch.prom());
  for (int cycle = 0; cycle < cycles; cycle++) {
    const unsigned short address = processor.registers().r(pc);
    cyclesAway += cycle >= cycles - loopingCycles && address != bootLoop && address != bootLoop + 1 ? 1 : 0;
    otherTasks += processor.onDeckTask() == Task::EMULATOR ? 0 : 1;
    processor.cycle();
  }
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    if (mainMemory.read(address) != 0) {
      nonZero[address] = mainMemory.read(address);
    }
  }
  CHECK(nonZero == stored);
  CHECK(cyclesAway == 0);
  CHECK(otherTasks == 0);
}

struct TaskAddress {
  Task task;
  int  address;

  bool operator==(const TaskAddress& other) const {
    return task == other.task && address == other.address;
  }

};

TEST_CASE("Alto II boot with the disk sector task's wakeup raised after the first microcycle, as reset raises it (schematic 22b): the emulator task runs NOVEM at 0 and INXB at 522B to 524B, the instruction after INXB's TASK, then KSEC starts at its reset location 4 (AltoIICode3.mu: !17,20,NOVEM,,,,KSEC) and goes on to KPOQ at 1574B, whose CLRSTAT stops the run, as no disk controller answers it here (the addresses MU gives these labels, as altoROMs/dsm.txt lists them)" * doctest::skip(WITHOUT_PROMS)) {
  const std::vector<TaskAddress> expected = { { Task::EMULATOR, 0 }, { Task::EMULATOR, 0522 }, { Task::EMULATOR, 0523 }, { Task::EMULATOR, 0524 }, { Task::KSEC, 4 }, { Task::KSEC, 01574 } };
  const PROMImageFiles           proms(AltoIIPROMs::folder());
  const MicroInstructionROM      rom(&proms);
  const ConstantROM              constants(&proms);
  const NewDispatchPROMFile      dispatch;
  InputDevices                   devices;
  XMMainMemory                   mainMemory(&devices);
  Processor                      processor(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM);
  std::vector<TaskAddress>       run;
  bool                           stopped  = false;
  processor.configureDispatchPROM(dispatch.prom());
  for (int cycle = 0; !stopped && run.size() <= expected.size(); cycle++) {
    const TaskAddress onDeck = { processor.onDeckTask(), processor.onDeckAddress() };
    if (run.empty() || !(run.back() == onDeck)) {
      run.push_back(onDeck);
    }
    try {
      processor.cycle();
    } catch (const std::logic_error&) {
      stopped = true;
    }
    if (cycle == 0) {
      processor.priorityEncoder()->assertWakeup(Task::KSEC);
    }
  }
  CHECK(stopped);
  CHECK(run == expected);
}

TEST_SUITE_END();
