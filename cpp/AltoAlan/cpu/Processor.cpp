#include "Processor.hpp"

#include "cpu/UnemulatedFunctionRefusal.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


Processor::Processor(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory) :
  _oneKRAMConfiguration(),
  _controlRAM(&_oneKRAMConfiguration),
  _microInstructionBanks(microInstructionMemory, &_controlRAM, &_oneKRAMConfiguration),
  _ramRelatedFunctions(&_controlRAM, &_microInstructionBanks),
  _constantMemory(constantMemory),
  _bus(),
  _alu(),
  _shifter(),
  _addressModifier(),
  _emulatorFunctions(&_oneKRAMConfiguration),
  _unemulatedFunctions(),
  _mainMemory(mainMemory),
  _altoIIXM(),
  _systemType(&_altoIIXM),
  _memoryInterface(_altoIIXM.newMemoryInterface(mainMemory)),
  _registers(),
  _onDeck(NULL),
  _priorityEncoder(),
  _currentTask(Task::EMULATOR),
  _onDeckTask(Task::EMULATOR),
  _onDeckAddress(0),
  _lastExecutedTask(Task::EMULATOR),
  _noClockStopObserver(),
  _clockStopObserver(&_noClockStopObserver)
{
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _taskSpecificFunctions[task] = &_unemulatedFunctions;
  }
  _taskSpecificFunctions[(int) Task::EMULATOR] = &_emulatorFunctions;
  startTasksAtTheirNumbers();
  fetch();
}

void Processor::configureControlMemory(const ControlMemoryConfiguration* configuration) {
  _controlRAM.configure(configuration);
  _microInstructionBanks.configure(configuration);
  _emulatorFunctions.configure(configuration);
}

Processor::~Processor() {
  delete _memoryInterface;
}

void Processor::configureSystemType(const SystemType* systemType) {
  delete _memoryInterface;
  _memoryInterface = systemType->newMemoryInterface(_mainMemory);
  _systemType      = systemType;
}

const Registers& Processor::registers() const {
  return _registers;
}

Registers& Processor::loadableRegisters() {
  return _registers;
}

const ControlRAM& Processor::controlRAM() const {
  return _controlRAM;
}

MicroInstructionBank Processor::bank(Task task) const {
  return _microInstructionBanks.bank(task);
}

unsigned short Processor::resetModeRegister() const {
  return _microInstructionBanks.resetModeRegister();
}

const MemoryInterface& Processor::memoryInterface() const {
  return *_memoryInterface;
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

void Processor::connect(Task task, TaskSpecificFunctions* functions) {
  _taskSpecificFunctions[(int) task] = functions;
}

void Processor::configureDispatchPROM(const DispatchMemory* dispatch) {
  _emulatorFunctions.configureDispatchPROM(dispatch);
}

void Processor::connectEthernet(EthernetInterface* ethernet) {
  _emulatorFunctions.connectEthernet(ethernet);
}

void Processor::connectMouse(Mouse* mouse) {
  _bus.connectMouse(mouse);
}

void Processor::connectClockStopObserver(ClockStopObserver* observer) {
  _clockStopObserver = observer;
}

bool Processor::hasWakeup(Task task) const {
  return _priorityEncoder.hasWakeup(task);
}

PriorityEncoder* Processor::priorityEncoder() {
  return &_priorityEncoder;
}

void Processor::assertWakeup(Task task) {
  _priorityEncoder.assertWakeup(task);
}

void Processor::removeWakeup(Task task) {
  _priorityEncoder.removeWakeup(task);
}

void Processor::cycle() {
  const MicroInstruction& instruction      = *_onDeck;
  const Task              executingTask    = _onDeckTask;
  const int               executingAddress = _onDeckAddress;
  const Task              fetchingTask     = _currentTask;
  _memoryInterface->cycle();
  if (_ramRelatedFunctions.takesSystemClockStop()) {
    reportMemoryWaitDuringClockStop(instruction, executingTask);
    return;
  }
  refuseUnemulated(instruction, executingTask);
  taskSpecificFunctions(executingTask)->executing();
  if (isSuspended(instruction)) {
    return;
  }
  completeSWMODE(executingTask);
  const bool softwareBoot = takesSoftwareBoot(executingTask);
  fetch();
  const int modifier = execute(instruction, executingTask, executingAddress);
  if (softwareBoot) {
    silentBoot();
  }
  _mpc[(int) fetchingTask] |= modifier;
  if (_onDeckTask != executingTask) {
    taskSpecificFunctions(_onDeckTask)->switchedTo();
  }
  if (switchesTask(instruction, executingTask)) {
    _currentTask = _priorityEncoder.highestPriorityTask();
  }
  _lastExecutedTask = executingTask;
}

void Processor::refuseUnemulated(const MicroInstruction& instruction, Task task) const {
  if (!taskSpecificFunctions(task)->isEmulated(instruction)) {
    throw std::logic_error(UnemulatedFunctionRefusal(taskSpecificFunctions(task), task, _onDeckAddress).message(instruction));
  }
}

TaskSpecificFunctions* Processor::taskSpecificFunctions(Task task) const {
  return _taskSpecificFunctions[(int) task];
}

bool Processor::isSuspended(const MicroInstruction& instruction) const {
  if (instruction.f1() == SpecialFunction1::LOAD_MAR) {
    return !_memoryInterface->isReadyForMAR();
  }
  if (waitsForReadMD(instruction)) {
    return !_memoryInterface->isReadyForReadMD();
  }
  if (loadsMD(instruction)) {
    return !_memoryInterface->isReadyForLoadMD();
  }
  return false;
}

void Processor::reportMemoryWaitDuringClockStop(const MicroInstruction& instruction, Task task) const {
  if (isSuspended(instruction)) {
    _clockStopObserver->clockStopCoincidesWithMemoryWait(task, _onDeckAddress);
  }
}

bool Processor::readsMD(const MicroInstruction& instruction) const {
  return instruction.bs() == BusSource::READ_MD && !instruction.readsConstant();
}

bool Processor::waitsForReadMD(const MicroInstruction& instruction) const {
  return readsMD(instruction) || (loadsMD(instruction) && instruction.bs() == BusSource::READ_MD);
}

bool Processor::loadsMD(const MicroInstruction& instruction) const {
  return instruction.f2() == SpecialFunction2::LOAD_MD && instruction.f1() != SpecialFunction1::LOAD_MAR;
}

void Processor::fetch() {
  _onDeckAddress           = _mpc[(int) _currentTask];
  _onDeck                  = &_microInstructionBanks.read(_currentTask, _onDeckAddress);
  _onDeckTask              = _currentTask;
  _mpc[(int) _currentTask] = _onDeck->next();
}

bool Processor::takesSoftwareBoot(Task task) {
  if (task != Task::EMULATOR || !_emulatorFunctions.isSoftwareBootRequested()) {
    return false;
  }
  _emulatorFunctions.clearSoftwareBootRequest();
  return true;
}

void Processor::silentBoot() {
  startTasksAtTheirNumbers();
  _microInstructionBanks.reset();
  _emulatorFunctions.resetSRegisterBank();
  _mainMemory->resetBankRegisters();
  _priorityEncoder.assertWakeup(Task::KSEC);
  fetch();
}

void Processor::startTasksAtTheirNumbers() {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _mpc[task] = task;
  }
}

bool Processor::switchesTask(const MicroInstruction& instruction, Task task) const {
  return instruction.f1() == SpecialFunction1::TASK && task == _lastExecutedTask;
}

bool Processor::usesRAMRelatedFunctions(Task task) const {
  return task == Task::EMULATOR;
}

int Processor::execute(const MicroInstruction& instruction, Task task, int address) {
  const unsigned short busWord       = completeRDRAM(bus(instruction, task), task, address);
  const ALUOutput      aluOutput     = alu(instruction, busWord);
  const unsigned short shifterOutput = _shifter.shift(instruction.f1(), _registers.l());
  completeWRTRAM(aluOutput.word(), task);
  executeF1(instruction, busWord, task);
  const int modifier = nextModifier(instruction, busWord, shifterOutput, task);
  loadR(instruction, shifterOutput, task);
  loadT(instruction, busWord, aluOutput.word());
  loadL(instruction, aluOutput, task);
  startMemoryReference(instruction, aluOutput.word(), task);
  store(instruction, busWord);
  block(instruction, task);
  return modifier;
}

void Processor::completeSWMODE(Task task) {
  if (usesRAMRelatedFunctions(task)) {
    _ramRelatedFunctions.completeSWMODE(task, _mpc[(int) task]);
  }
}

unsigned short Processor::completeRDRAM(unsigned short busWord, Task task, int address) {
  if (!usesRAMRelatedFunctions(task)) {
    return busWord;
  }
  return _ramRelatedFunctions.completeRDRAM(busWord, address);
}

void Processor::completeWRTRAM(unsigned short aluWord, Task task) {
  if (usesRAMRelatedFunctions(task)) {
    _ramRelatedFunctions.completeWRTRAM(_registers.m(), aluWord);
  }
}

void Processor::executeF1(const MicroInstruction& instruction, unsigned short busWord, Task task) {
  if (usesRAMRelatedFunctions(task) && RAMRelatedFunctions::isRAMRelated(instruction.f1())) {
    _ramRelatedFunctions.executeF1(instruction.f1(), busWord);
    return;
  }
  executeTaskSpecificF1(instruction, busWord, task);
}

void Processor::executeTaskSpecificF1(const MicroInstruction& instruction, unsigned short busWord, Task task) {
  if (instruction.hasTaskSpecificF1()) {
    taskSpecificFunctions(task)->executeF1(instruction.f1(), busWord);
  }
}

int Processor::nextModifier(const MicroInstruction& instruction, unsigned short busWord, unsigned short shifterOutput, Task task) {
  if (!instruction.hasTaskSpecificF2()) {
    return _addressModifier.modify(instruction.f2(), busWord, shifterOutput, _registers.aluc0());
  }
  return taskSpecificFunctions(task)->executeF2(instruction, busWord, &_registers);
}

unsigned short Processor::bus(const MicroInstruction& instruction, Task task) {
  const unsigned short word = gatedSources(instruction, task);
  if (!instruction.hasTaskSpecificF1()) {
    return word;
  }
  return Word16::fromInt(word & taskSpecificFunctions(task)->f1BusSource(instruction));
}

unsigned short Processor::gatedSources(const MicroInstruction& instruction, Task task) {
  if (instruction.readsConstant()) {
    return constant(instruction);
  }
  const unsigned short source = busSource(instruction, task);
  if ((int) instruction.bs() >= (int) FIRST_MASKED_SOURCE) {
    return Word16::fromInt(source & constant(instruction));
  }
  return source;
}

int Processor::rsel(const MicroInstruction& instruction, Task task) const {
  return taskSpecificFunctions(task)->rsel(instruction, _registers);
}

unsigned short Processor::constant(const MicroInstruction& instruction) const {
  return _constantMemory->read(instruction.constantAddress());
}

unsigned short Processor::busSource(const MicroInstruction& instruction, Task task) {
  if (readsMD(instruction)) {
    return _memoryInterface->readMD();
  }
  if (instruction.hasTaskSpecificBS()) {
    return taskSpecificFunctions(task)->executeBS(instruction, &_registers);
  }
  if (instruction.bs() == BusSource::READ_DISP) {
    return _emulatorFunctions.disp(_registers.ir());
  }
  return _bus.drive(instruction.bs(), _registers.r(rsel(instruction, task)));
}

ALUOutput Processor::alu(const MicroInstruction& instruction, unsigned short busWord) const {
  return _alu.execute(instruction.aluf(), busWord, _registers.t(), _registers.skip());
}

void Processor::loadR(const MicroInstruction& instruction, unsigned short shifterOutput, Task task) {
  if (instruction.bs() == BusSource::LOAD_R && !instruction.readsConstant() && !taskSpecificFunctions(task)->replacesLoadR(instruction)) {
    _registers.loadR(rsel(instruction, task), shifterOutput);
  }
}

void Processor::loadT(const MicroInstruction& instruction, unsigned short busWord, unsigned short aluWord) {
  if (instruction.loadT()) {
    _registers.loadT(instruction.loadTFromALU() ? aluWord : busWord);
    loadControlRAMAddressRegister(aluWord);
  }
}

void Processor::loadControlRAMAddressRegister(unsigned short aluWord) {
  _controlRAM.loadAddress(aluWord);
}

void Processor::loadL(const MicroInstruction& instruction, const ALUOutput& aluOutput, Task task) {
  if (instruction.loadL()) {
    _registers.loadL(aluOutput.word());
    if (usesRAMRelatedFunctions(task)) {
      _registers.loadM(aluOutput.word());
    }
    _registers.loadALUC0(aluOutput.carry());
  }
}

void Processor::startMemoryReference(const MicroInstruction& instruction, unsigned short aluWord, Task task) {
  if (instruction.f1() == SpecialFunction1::LOAD_MAR) {
    _memoryInterface->loadMAR(aluWord, task, instruction.f2() == SpecialFunction2::LOAD_MD);
  }
}

void Processor::store(const MicroInstruction& instruction, unsigned short busWord) {
  if (loadsMD(instruction)) {
    _memoryInterface->loadMD(busWord);
  }
}

void Processor::block(const MicroInstruction& instruction, Task task) {
  if (_systemType->blocks(instruction, task)) {
    taskSpecificFunctions(task)->block();
  }
}
