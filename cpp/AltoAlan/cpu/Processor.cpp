#include "Processor.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


Processor::Processor(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory) :
  _microInstructionMemory(microInstructionMemory),
  _constantMemory(constantMemory),
  _bus(),
  _alu(),
  _shifter(),
  _addressModifier(),
  _emulatorFunctions(),
  _memoryInterface(mainMemory),
  _registers(),
  _onDeck(NULL),
  _priorityEncoder(),
  _currentTask(Task::EMULATOR),
  _onDeckTask(Task::EMULATOR),
  _onDeckAddress(0),
  _lastExecutedTask(Task::EMULATOR)
{
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _mpc[task] = task;
  }
  fetch();
}

Registers& Processor::registers() {
  return _registers;
}

const MemoryInterface& Processor::memoryInterface() const {
  return _memoryInterface;
}

int Processor::mpc(Task task) const {
  return _mpc[(int) task];
}

Task Processor::currentTask() const {
  return _currentTask;
}

Task Processor::onDeckTask() const {
  return _onDeckTask;
}

int Processor::onDeckAddress() const {
  return _onDeckAddress;
}

void Processor::assertWakeup(Task task) {
  _priorityEncoder.assertWakeup(task);
}

void Processor::removeWakeup(Task task) {
  _priorityEncoder.removeWakeup(task);
}

void Processor::cycle() {
  const MicroInstruction& instruction   = *_onDeck;
  const Task              executingTask = _onDeckTask;
  const Task              fetchingTask  = _currentTask;
  _memoryInterface.cycle();
  refuseUnemulated(instruction, executingTask);
  if (isSuspended(instruction)) {
    return;
  }
  fetch();
  _mpc[(int) fetchingTask] |= execute(instruction, executingTask);
  if (switchesTask(instruction, executingTask)) {
    _currentTask = _priorityEncoder.highestPriorityTask();
  }
  _lastExecutedTask = executingTask;
}

void Processor::refuseUnemulated(const MicroInstruction& instruction, Task task) const {
  if (instruction.hasTaskSpecificF1()) {
    throw std::logic_error("task-specific F1 not emulated yet");
  }
  if (!isEmulated(instruction, task)) {
    throw std::logic_error("task-specific F2 not emulated yet");
  }
}

bool Processor::isEmulated(const MicroInstruction& instruction, Task task) const {
  return !instruction.hasTaskSpecificF2() || (task == Task::EMULATOR && _emulatorFunctions.isEmulated(instruction.f2()));
}

bool Processor::isSuspended(const MicroInstruction& instruction) const {
  if (instruction.f1() == SpecialFunction1::LOAD_MAR) {
    return !_memoryInterface.isReadyForMAR();
  }
  if (readsMD(instruction)) {
    return !_memoryInterface.isReadyForReadMD();
  }
  if (loadsMD(instruction)) {
    return !_memoryInterface.isReadyForLoadMD();
  }
  return false;
}

bool Processor::readsMD(const MicroInstruction& instruction) const {
  return instruction.bs() == BusSource::READ_MD && !readsConstant(instruction);
}

bool Processor::loadsMD(const MicroInstruction& instruction) const {
  return instruction.f2() == SpecialFunction2::LOAD_MD && instruction.f1() != SpecialFunction1::LOAD_MAR;
}

void Processor::fetch() {
  _onDeckAddress           = _mpc[(int) _currentTask];
  _onDeck                  = &_microInstructionMemory->read(_onDeckAddress);
  _onDeckTask              = _currentTask;
  _mpc[(int) _currentTask] = _onDeck->next();
}

bool Processor::switchesTask(const MicroInstruction& instruction, Task task) const {
  return instruction.f1() == SpecialFunction1::TASK && task == _lastExecutedTask;
}

bool Processor::isRAMRelated(Task task) const {
  return task == Task::EMULATOR;
}

int Processor::execute(const MicroInstruction& instruction, Task task) {
  const unsigned short busWord       = bus(instruction);
  const ALUOutput      aluOutput     = alu(instruction, busWord);
  const unsigned short shifterOutput = _shifter.shift(instruction.f1(), _registers.l());
  const int            modifier      = nextModifier(instruction, busWord, shifterOutput);
  loadR(instruction, shifterOutput);
  loadT(instruction, busWord, aluOutput.word());
  loadL(instruction, aluOutput, task);
  startMemoryReference(instruction, aluOutput.word());
  store(instruction, busWord);
  executeTaskSpecific(instruction, busWord);
  return modifier;
}

int Processor::nextModifier(const MicroInstruction& instruction, unsigned short busWord, unsigned short shifterOutput) const {
  if (!instruction.hasTaskSpecificF2()) {
    return _addressModifier.modify(instruction.f2(), busWord, shifterOutput, _registers.aluc0());
  }
  return _emulatorFunctions.modify(instruction.f2(), busWord, _registers.ir());
}

unsigned short Processor::bus(const MicroInstruction& instruction) {
  if (readsConstant(instruction)) {
    return constant(instruction);
  }
  const unsigned short source = busSource(instruction);
  if ((int) instruction.bs() > (int) LAST_UNMASKED_SOURCE) {
    return Word16::fromInt(source & constant(instruction));
  }
  return source;
}

int Processor::rsel(const MicroInstruction& instruction) const {
  return _emulatorFunctions.rsel(instruction.f2(), instruction.rsel(), _registers.ir());
}

unsigned short Processor::constant(const MicroInstruction& instruction) const {
  return _constantMemory->read(instruction.constantAddress());
}

unsigned short Processor::busSource(const MicroInstruction& instruction) {
  if (readsMD(instruction)) {
    return _memoryInterface.readMD();
  }
  if (instruction.bs() == BusSource::READ_DISP) {
    return _emulatorFunctions.disp(_registers.ir());
  }
  return _bus.drive(instruction.bs(), _registers.r(rsel(instruction)));
}

bool Processor::readsConstant(const MicroInstruction& instruction) const {
  return instruction.f1() == SpecialFunction1::CONSTANT || instruction.f2() == SpecialFunction2::CONSTANT;
}

ALUOutput Processor::alu(const MicroInstruction& instruction, unsigned short busWord) const {
  return _alu.execute(instruction.aluf(), busWord, _registers.t(), _registers.skip());
}

void Processor::loadR(const MicroInstruction& instruction, unsigned short shifterOutput) {
  if (instruction.bs() == BusSource::LOAD_R && !readsConstant(instruction)) {
    _registers.loadR(rsel(instruction), shifterOutput);
  }
}

void Processor::loadT(const MicroInstruction& instruction, unsigned short busWord, unsigned short aluWord) {
  if (instruction.loadT()) {
    _registers.loadT(instruction.loadTFromALU() ? aluWord : busWord);
  }
}

void Processor::loadL(const MicroInstruction& instruction, const ALUOutput& aluOutput, Task task) {
  if (instruction.loadL()) {
    _registers.loadL(aluOutput.word());
    if (isRAMRelated(task)) {
      _registers.loadM(aluOutput.word());
    }
    _registers.loadALUC0(aluOutput.carry());
  }
}

void Processor::startMemoryReference(const MicroInstruction& instruction, unsigned short aluWord) {
  if (instruction.f1() == SpecialFunction1::LOAD_MAR) {
    _memoryInterface.loadMAR(aluWord);
  }
}

void Processor::store(const MicroInstruction& instruction, unsigned short busWord) {
  if (loadsMD(instruction)) {
    _memoryInterface.loadMD(busWord);
  }
}

void Processor::executeTaskSpecific(const MicroInstruction& instruction, unsigned short busWord) {
  if (instruction.f2() == EmulatorFunctions::LOAD_IR) {
    _registers.loadIR(busWord);
    _registers.loadSKIP(false);
  }
}
