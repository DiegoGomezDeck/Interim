#include "Processor.hpp"

#include "cpu/MicrocodeNames.hpp"
#include "cpu/NovaInstruction.hpp"
#include "cpu/UnemulatedFunctionRefusal.hpp"
#include "words/Octal.hpp"
#include "words/Word16.hpp"


Processor::Processor(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory, const SystemType* systemType, const ControlMemoryConfiguration* controlMemory, const DispatchMemory* dispatch) :
  _controlRAM(controlMemory),
  _microInstructionBanks(microInstructionMemory, &_controlRAM, controlMemory),
  _ramRelatedFunctions(&_controlRAM, &_microInstructionBanks),
  _sRegisterFunctions(controlMemory),
  _constantMemory(constantMemory),
  _bus(),
  _alu(),
  _shifter(),
  _addressModifier(),
  _emulatorFunctions(&_sRegisterFunctions, dispatch),
  _unemulatedFunctions(),
  _mainMemory(mainMemory),
  _systemType(systemType),
  _memoryInterface(systemType->newMemoryInterface(mainMemory)),
  _registers(),
  _onDeck(NULL),
  _priorityEncoder(),
  _currentTask(Task::EMULATOR),
  _onDeckTask(Task::EMULATOR),
  _onDeckAddress(0),
  _switchesTask(false),
  _stopsSystemClock(false),
  _resetCyclesLeft(0),
  _noClockStopObserver(),
  _clockStopObserver(&_noClockStopObserver),
  _halted(false),
  _haltReason()
{
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _taskSpecificFunctions[task] = &_unemulatedFunctions;
    _ramRelated[task]            = false;
  }
  connectRAMRelated(Task::EMULATOR, &_emulatorFunctions);
  startTasksAtTheirNumbers();
  fetch();
}

Processor::~Processor() {
  delete _memoryInterface;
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

void Processor::connectRAMRelated(Task task, TaskSpecificFunctions* functions) {
  connect(task, functions);
  _ramRelated[(int) task] = true;
}

void Processor::connectEthernet(EthernetInterface* ethernet) {
  _emulatorFunctions.connectEthernet(ethernet);
}

void Processor::connectSIOBoard(SIOBoard* board) {
  _emulatorFunctions.connectSIOBoard(board);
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

bool Processor::isHalted() const {
  return _halted;
}

bool Processor::stopsSystemClock() const {
  return _stopsSystemClock;
}

const std::string& Processor::haltReason() const {
  return _haltReason;
}

void Processor::cycle() {
  if (_halted) {
    return;
  }
  const MicroInstruction& instruction      = *_onDeck;
  const Task              executingTask    = _onDeckTask;
  const int               executingAddress = _onDeckAddress;
  const Task              fetchingTask     = _currentTask;
  _stopsSystemClock = false;
  _memoryInterface->cycle();
  if (holdsReset()) {
    return;
  }
  if (_ramRelatedFunctions.takesSystemClockStop()) {
    _stopsSystemClock = true;
    completeTASK();
    return;
  }
  if (haltsAt(instruction, executingTask)) {
    return;
  }
  taskSpecificFunctions(executingTask)->executing();
  if (isSuspended(instruction)) {
    _stopsSystemClock = true;
    spendClockStopInMemoryWait(executingTask);
    return;
  }
  completeSWMODE(executingTask);
  const bool softwareBoot = takesSoftwareBoot(executingTask);
  fetch();
  const int modifier = execute(instruction, executingTask, executingAddress);
  _switchesTask = instruction.f1() == SpecialFunction1::TASK;
  if (softwareBoot) {
    silentBoot();
  }
  _mpc[(int) fetchingTask] |= modifier;
  if (_onDeckTask != executingTask) {
    taskSpecificFunctions(_onDeckTask)->switchedTo();
  }
  if (!_ramRelatedFunctions.stopsSystemClock()) {
    completeTASK();
  }
}

void Processor::completeTASK() {
  if (_switchesTask) {
    _currentTask  = _priorityEncoder.highestPriorityTask();
    _switchesTask = false;
  }
}

bool Processor::haltsAt(const MicroInstruction& instruction, Task task) {
  if (refuses(instruction, task)) {
    halt(UnemulatedFunctionRefusal(taskSpecificFunctions(task), task, _onDeckAddress).message(instruction));
  } else if (!_alu.defines(instruction.aluf())) {
    halt(MicrocodeNames::location(task, _onDeckAddress) + ": ALUF " + Octal::text((int) instruction.aluf()) + " undefined");
  } else if (_ramRelatedFunctions.accessesUndefinedBank()) {
    halt(MicrocodeNames::location(task, _onDeckAddress) + ": BANKSEL 3 undefined");
  }
  return _halted;
}

bool Processor::refuses(const MicroInstruction& instruction, Task task) const {
  return !taskSpecificFunctions(task)->isEmulated(instruction);
}

void Processor::halt(const std::string& reason) {
  _halted     = true;
  _haltReason = reason;
}

TaskSpecificFunctions* Processor::taskSpecificFunctions(Task task) const {
  return _taskSpecificFunctions[(int) task];
}

bool Processor::isSuspended(const MicroInstruction& instruction) const {
  if (instruction.f1() == SpecialFunction1::LOAD_MAR) {
    return !_memoryInterface->isReadyForMAR();
  }
  if (instruction.readsMD()) {
    return !_memoryInterface->isReadyForReadMD();
  }
  if (loadsMD(instruction)) {
    return !_memoryInterface->isReadyForLoadMD();
  }
  return false;
}

void Processor::spendClockStopInMemoryWait(Task task) {
  if (_ramRelatedFunctions.spendsSystemClockStopInMemoryWait()) {
    _clockStopObserver->clockStopCoincidesWithMemoryWait(task, _onDeckAddress);
  }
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
  _sRegisterFunctions.reset();
  _mainMemory->bootstrap();
  _priorityEncoder.assertWakeup(Task::KSEC);
  _currentTask     = Task::EMULATOR;
  _switchesTask    = false;
  _resetCyclesLeft = RESET_CYCLES;
  fetch();
}

bool Processor::holdsReset() {
  if (_resetCyclesLeft == 0) {
    return false;
  }
  _resetCyclesLeft--;
  return true;
}

void Processor::startTasksAtTheirNumbers() {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _mpc[task] = task;
  }
}

bool Processor::usesRAMRelatedFunctions(Task task) const {
  return _ramRelated[(int) task];
}

int Processor::execute(const MicroInstruction& instruction, Task task, int address) {
  const unsigned short busWord       = _ramRelatedFunctions.completeRDRAM(bus(instruction, task), address);
  const ALUOutput      aluOutput     = alu(instruction, busWord);
  const unsigned short shifterOutput = _shifter.shift(instruction.f1(), _registers.l());
  _ramRelatedFunctions.completeWRTRAM(_registers.m(), aluOutput.word());
  executeF1(instruction, busWord, aluOutput.word(), task);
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

void Processor::executeF1(const MicroInstruction& instruction, unsigned short busWord, unsigned short aluWord, Task task) {
  if (usesRAMRelatedFunctions(task) && RAMRelatedFunctions::isRAMRelated(instruction.f1())) {
    _ramRelatedFunctions.executeF1(instruction.f1(), aluWord);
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
  return Word16::fromInt(word & taskSpecificFunctions(task)->busAND(instruction));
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
  if (instruction.readsMD()) {
    return _memoryInterface->readMD();
  }
  if (instruction.hasTaskSpecificBS()) {
    return taskSpecificBusSource(instruction, task);
  }
  if (instruction.bs() == BusSource::READ_DISP) {
    return NovaInstruction::disp(_registers.ir());
  }
  return _bus.drive(instruction.bs(), _registers.r(rsel(instruction, task)));
}

unsigned short Processor::taskSpecificBusSource(const MicroInstruction& instruction, Task task) {
  if (usesRAMRelatedFunctions(task)) {
    return _sRegisterFunctions.executeBS(task, instruction, &_registers);
  }
  return taskSpecificFunctions(task)->executeBS(instruction, &_registers);
}

ALUOutput Processor::alu(const MicroInstruction& instruction, unsigned short busWord) const {
  return _alu.execute(instruction.aluf(), busWord, _registers.t(), _registers.skip());
}

void Processor::loadR(const MicroInstruction& instruction, unsigned short shifterOutput, Task task) {
  if (instruction.loadsR() && !taskSpecificFunctions(task)->replacesLoadR(instruction)) {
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
    _memoryInterface->loadMAR(aluWord, task, instruction.f2() == SpecialFunction2::LOAD_MD, instruction.startsRefresh());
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
  if (_systemType->clearsWAKEMRT(instruction)) {
    taskSpecificFunctions(Task::MRT)->block();
  }
}

void Processor::saveTo(SnapshotWriter* writer) const {
  _registers.saveTo(writer);
  _controlRAM.saveTo(writer);
  _microInstructionBanks.saveTo(writer);
  _ramRelatedFunctions.saveTo(writer);
  _sRegisterFunctions.saveTo(writer);
  _emulatorFunctions.saveTo(writer);
  _memoryInterface->saveTo(writer);
  _priorityEncoder.saveTo(writer);
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    writer->writeInt(_mpc[task]);
  }
  writer->writeInt((int) _currentTask);
  writer->writeInt((int) _onDeckTask);
  writer->writeInt(_onDeckAddress);
  writer->writeBool(_switchesTask);
  writer->writeInt(_resetCyclesLeft);
  writer->writeBool(_halted);
  writer->writeText(_haltReason);
}

void Processor::restoreFrom(SnapshotReader* reader) {
  _registers.restoreFrom(reader);
  _controlRAM.restoreFrom(reader);
  _microInstructionBanks.restoreFrom(reader);
  _ramRelatedFunctions.restoreFrom(reader);
  _sRegisterFunctions.restoreFrom(reader);
  _emulatorFunctions.restoreFrom(reader);
  _memoryInterface->restoreFrom(reader);
  _priorityEncoder.restoreFrom(reader);
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _mpc[task] = reader->readInt();
  }
  _currentTask     = (Task) reader->readInt();
  _onDeckTask      = (Task) reader->readInt();
  _onDeckAddress   = reader->readInt();
  _onDeck          = &_microInstructionBanks.read(_onDeckTask, _onDeckAddress);
  _switchesTask    = reader->readBool();
  _resetCyclesLeft = reader->readInt();
  _halted          = reader->readBool();
  _haltReason      = reader->readText();
}
