#ifndef Processor_hpp
#define Processor_hpp

#include "cpu/ALU.hpp"
#include "cpu/ALUOutput.hpp"
#include "cpu/AddressModifier.hpp"
#include "cpu/Bus.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/ClockStopObserver.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/DispatchMemory.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/EthernetInterface.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Mouse.hpp"
#include "cpu/NoClockStopObserver.hpp"
#include "cpu/NoDeviceFunctions.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SIOBoard.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SRegisterFunctions.hpp"
#include "cpu/Shifter.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/SystemType.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <string>


class Processor {
private:
  static const BusSource FIRST_MASKED_SOURCE = BusSource::TASK_SPECIFIC_4;
  static const int       RESET_CYCLES        = PriorityEncoder::TASK_COUNT;
  static const int       NO_MODIFIER         = 0;

  ControlRAM                          _controlRAM;
  MicroInstructionBanks               _microInstructionBanks;
  RAMRelatedFunctions                 _ramRelatedFunctions;
  SRegisterFunctions                  _sRegisterFunctions;
  const ConstantMemory* const         _constantMemory;
  Bus                                 _bus;
  const ALU                           _alu;
  const Shifter                       _shifter;
  const AddressModifier               _addressModifier;
  EmulatorFunctions                   _emulatorFunctions;
  NoDeviceFunctions                   _noDeviceFunctions;
  TaskSpecificFunctions*              _taskSpecificFunctions[PriorityEncoder::TASK_COUNT];
  bool                                _ramRelated[PriorityEncoder::TASK_COUNT];
  MainMemory* const                   _mainMemory;
  const SystemType* const             _systemType;
  MemoryInterface* const              _memoryInterface;
  Registers                           _registers;
  const MicroInstruction*             _onDeck;
  int                                 _mpc[PriorityEncoder::TASK_COUNT];
  PriorityEncoder                     _priorityEncoder;
  Task                                _currentTask;
  Task                                _onDeckTask;
  int                                 _onDeckAddress;
  bool                                _switchesTask;
  bool                                _stoppedSystemClockThisCycle;
  int                                 _resetCyclesLeft;
  NoClockStopObserver                 _noClockStopObserver;
  ClockStopObserver*                  _clockStopObserver;
  bool                                _halted;
  std::string                         _haltReason;

  bool haltsAt(const MicroInstruction& instruction, Task task);

  bool refuses(const MicroInstruction& instruction, Task task) const;

  void halt(const std::string& reason);

  bool isSuspended(const MicroInstruction& instruction) const;

  void spendClockStopInMemoryWait(Task task);

  bool loadsMD(const MicroInstruction& instruction) const;

  void fetch();

  bool usesRAMRelatedFunctions(Task task) const;

  unsigned short bus(const MicroInstruction& instruction, Task task);

  unsigned short gatedSources(const MicroInstruction& instruction, Task task);

  void completeSWMODE(Task task);

  unsigned short busSource(const MicroInstruction& instruction, Task task);

  unsigned short taskSpecificBusSource(const MicroInstruction& instruction, Task task);

  unsigned short constant(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, Task task) const;


  ALUOutput alu(const MicroInstruction& instruction, unsigned short busWord) const;

  void loadR(const MicroInstruction& instruction, unsigned short shifterOutput, Task task);

  void loadT(const MicroInstruction& instruction, unsigned short busWord, unsigned short aluWord);

  void loadControlRAMAddressRegister(unsigned short aluWord);

  void loadL(const MicroInstruction& instruction, const ALUOutput& aluOutput, Task task);

  void startMemoryReference(const MicroInstruction& instruction, unsigned short aluWord, Task task);

  void store(const MicroInstruction& instruction, unsigned short busWord);

  void block(const MicroInstruction& instruction, Task task);

  int executeF1(const MicroInstruction& instruction, unsigned short busWord, unsigned short aluWord, Task task);

  int executeTaskSpecificF1(const MicroInstruction& instruction, unsigned short busWord, Task task);

  int nextModifier(const MicroInstruction& instruction, unsigned short busWord, unsigned short shifterOutput, Task task);

  int execute(const MicroInstruction& instruction, Task task, int address);

  bool takesSoftwareBoot(Task task);

  void silentBoot();

  bool holdsReset();

  void completeTASK();

  void startTasksAtTheirNumbers();

public:
  Processor(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory, const SystemType* systemType, const ControlMemoryConfiguration* controlMemory, const DispatchMemory* dispatch);

  ~Processor();

  const Registers& registers() const;

  Registers& loadableRegisters();

  const ControlRAM& controlRAM() const;

  MicroInstructionBank bank(Task task) const;

  unsigned short resetModeRegister() const;

  const MemoryInterface& memoryInterface() const;

  int mpc(Task task) const;

  Task currentTask() const;

  Task onDeckTask() const;

  int onDeckAddress() const;

  bool hasWakeup(Task task) const;

  void connect(Task task, TaskSpecificFunctions* functions);

  void connectRAMRelated(Task task, TaskSpecificFunctions* functions);

  TaskSpecificFunctions* taskSpecificFunctions(Task task) const;

  void connectEthernet(EthernetInterface* ethernet);

  void connectSIOBoard(SIOBoard* board);

  void connectMouse(Mouse* mouse);

  void connectClockStopObserver(ClockStopObserver* observer);

  PriorityEncoder* priorityEncoder();

  bool isHalted() const;

  bool stoppedSystemClockThisCycle() const;

  const std::string& haltReason() const;

  void cycle();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
