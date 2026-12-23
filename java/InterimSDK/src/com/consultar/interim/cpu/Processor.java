package com.consultar.interim.cpu;

import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.MemoryInterface;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.microcode.Tasks;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class Processor {

   private static final BusSource FIRST_MASKED_SOURCE = BusSource.TASK_SPECIFIC_4;
   private static final int       RESET_CYCLES        = Tasks.COUNT;

   private ControlRAM              _controlRAM;
   private MicroInstructionBanks   _microInstructionBanks;
   private RAMRelatedFunctions     _ramRelatedFunctions;
   private SRegisterFunctions      _sRegisterFunctions;
   private final ConstantMemory    _constantMemory;
   private Bus                     _bus;
   private final ALU               _alu;
   private final Shifter           _shifter;
   private final AddressModifier   _addressModifier;
   private EmulatorFunctions       _emulatorFunctions;
   private NoDeviceFunctions       _noDeviceFunctions;
   private TaskSpecificFunctions[] _taskSpecificFunctions = new TaskSpecificFunctions[16];
   private boolean[]               _ramRelated            = new boolean[16];
   private final MainMemory        _mainMemory;
   private final SystemType        _systemType;
   private final MemoryInterface   _memoryInterface;
   private Registers               _registers;
   private TaskAnswers             _taskAnswers;
   private MicroInstruction        _onDeck;
   private int[]                   _mpc                   = new int[16];
   private PriorityEncoder         _priorityEncoder;
   private Task                    _currentTask;
   private Task                    _onDeckTask;
   private int                     _onDeckAddress;
   private boolean                 _switchesTask;
   private boolean                 _stoppedSystemClockThisCycle;
   private int                     _resetCyclesLeft;
   private NoClockStopObserver     _noClockStopObserver;
   private ClockStopObserver       _clockStopObserver;
   private boolean                 _halted;
   private String                  _haltReason;

   private boolean haltsAt(final MicroInstruction instruction, Task task) {
      if (!_taskAnswers.isEmulated()) {
         halt(new UnemulatedFunctionRefusal(taskSpecificFunctions(task), task, _onDeckAddress).message(instruction));
      }
      return _halted;
   }

   private void askTask(final MicroInstruction instruction, Task task) {
      _taskAnswers.startFor(instruction);
      if (instruction.concernsItsTask()) {
         taskSpecificFunctions(task).answer(instruction, _registers, _taskAnswers);
      }
   }

   private void halt(final String reason) {
      _halted     = true;
      _haltReason = reason;
   }

   private boolean isSuspended(final MicroInstruction instruction) {
      if (instruction.startsReference()) {
         return !_memoryInterface.isReadyForMAR();
      }
      if (instruction.readsMD()) {
         return !_memoryInterface.isReadyForReadMD();
      }
      if (instruction.loadsMD()) {
         return !_memoryInterface.isReadyForLoadMD();
      }
      return false;
   }

   private void spendClockStopInMemoryWait(Task task) {
      if (_ramRelatedFunctions.spendsSystemClockStopInMemoryWait()) {
         _clockStopObserver.clockStopCoincidesWithMemoryWait(task, _onDeckAddress);
      }
   }

   private void fetch() {
      _onDeckAddress                = _mpc[_currentTask.getValue()];
      _onDeck                       = _microInstructionBanks.read(_currentTask, _onDeckAddress);
      _onDeckTask                   = _currentTask;
      _mpc[_currentTask.getValue()] = _onDeck.next();
   }

   private boolean usesRAMRelatedFunctions(Task task) {
      return _ramRelated[task.getValue()];
   }

   private short bus(final MicroInstruction instruction, Task task) {
      final short word = gatedSources(instruction, task);
      return Word16.fromInt(word & 0xFFFF & (_taskAnswers.busAND() & 0xFFFF));
   }

   private short gatedSources(final MicroInstruction instruction, Task task) {
      if (instruction.readsConstant()) {
         return constant(instruction);
      }
      final short source = busSource(instruction, task);
      if (instruction.bs().getValue() >= Processor.FIRST_MASKED_SOURCE.getValue()) {
         return Word16.fromInt(source & 0xFFFF & (constant(instruction) & 0xFFFF));
      }
      return source;
   }

   private void completeSWMODE(Task task) {
      if (usesRAMRelatedFunctions(task)) {
         _ramRelatedFunctions.completeSWMODE(task, _mpc[task.getValue()]);
      }
   }

   private short busSource(final MicroInstruction instruction, Task task) {
      if (instruction.readsMD()) {
         return _memoryInterface.readMD();
      }
      if (instruction.hasTaskSpecificBS()) {
         return taskSpecificBusSource(instruction, task);
      }
      if (instruction.bs() == BusSource.READ_DISP) {
         return NovaInstruction.disp(_registers.ir());
      }
      return _bus.drive(instruction.bs(), _registers.r(_taskAnswers.rsel()));
   }

   private short taskSpecificBusSource(final MicroInstruction instruction, Task task) {
      if (usesRAMRelatedFunctions(task)) {
         return _sRegisterFunctions.executeBS(task, instruction, _registers);
      }
      return taskSpecificFunctions(task).executeBS(instruction, _registers);
   }

   private short constant(final MicroInstruction instruction) {
      return _constantMemory.read(instruction.constantAddress());
   }

   private ALUOutput alu(final MicroInstruction instruction, short busWord) {
      return _alu.execute(instruction.aluf(), busWord, _registers.t(), _registers.skip());
   }

   private void loadR(final MicroInstruction instruction, short shifterOutput) {
      if (instruction.loadsR() && !_taskAnswers.replacesLoadR()) {
         _registers.loadR(_taskAnswers.rsel(), shifterOutput);
      }
   }

   private void loadT(final MicroInstruction instruction, short busWord, short aluWord) {
      if (instruction.loadT()) {
         _registers.loadT(instruction.loadTFromALU() ? aluWord : busWord);
         loadControlRAMAddressRegister(aluWord);
      }
   }

   private void loadControlRAMAddressRegister(short aluWord) {
      _controlRAM.loadAddress(aluWord);
   }

   private void loadL(final MicroInstruction instruction, final ALUOutput aluOutput, Task task) {
      if (instruction.loadL()) {
         _registers.loadL(aluOutput.word());
         if (usesRAMRelatedFunctions(task)) {
            _registers.loadM(aluOutput.word());
         }
         _registers.loadALUC0(aluOutput.carry());
      }
   }

   private void startMemoryReference(final MicroInstruction instruction, short aluWord, Task task) {
      if (instruction.startsReference()) {
         _memoryInterface.loadMAR(aluWord, task, instruction.startsExtendedReference(), instruction.startsRefresh());
      }
   }

   private void store(final MicroInstruction instruction, short busWord) {
      if (instruction.loadsMD()) {
         _memoryInterface.loadMD(busWord);
      }
   }

   private void block(final MicroInstruction instruction, Task task) {
      if (instruction.f1() == SpecialFunction1.BLOCK) {
         taskSpecificFunctions(task).block();
      }
      if (instruction.startsRefresh() && _systemType.clearsWAKEMRT(instruction)) {
         taskSpecificFunctions(Task.MRT).block();
      }
   }

   private int executeF1(final MicroInstruction instruction, short busWord, short aluWord, Task task) {
      if (usesRAMRelatedFunctions(task) && RAMRelatedFunctions.isRAMRelated(instruction.f1())) {
         _ramRelatedFunctions.executeF1(instruction.f1(), aluWord);
         return AddressModifier.NONE;
      }
      return executeTaskSpecificF1(instruction, busWord, task);
   }

   private int executeTaskSpecificF1(final MicroInstruction instruction, short busWord, Task task) {
      if (!instruction.hasTaskSpecificF1()) {
         return AddressModifier.NONE;
      }
      return taskSpecificFunctions(task).executeF1(instruction.f1(), busWord);
   }

   private int nextModifier(final MicroInstruction instruction, short busWord, short shifterOutput, Task task) {
      if (!instruction.hasTaskSpecificF2()) {
         return _addressModifier.modify(instruction.f2(), busWord, shifterOutput, _registers.aluc0());
      }
      return taskSpecificFunctions(task).executeF2(instruction, busWord, _registers);
   }

   private int execute(final MicroInstruction instruction, Task task, int address) {
      final short     busWord       = _ramRelatedFunctions.completeRDRAM(bus(instruction, task), address);
      final ALUOutput aluOutput     = alu(instruction, busWord);
      final short     shifterOutput = _shifter.shift(instruction.f1(), _registers.l());
      _ramRelatedFunctions.completeWRTRAM(_registers.m(), aluOutput.word());
      final int f1Modifier = executeF1(instruction, busWord, aluOutput.word(), task);
      final int modifier   = f1Modifier | nextModifier(instruction, busWord, shifterOutput, task);
      loadR(instruction, shifterOutput);
      loadT(instruction, busWord, aluOutput.word());
      loadL(instruction, aluOutput, task);
      startMemoryReference(instruction, aluOutput.word(), task);
      store(instruction, busWord);
      block(instruction, task);
      return modifier;
   }

   private boolean takesSoftwareBoot(Task task) {
      if (task != Task.EMULATOR || !_emulatorFunctions.isSoftwareBootRequested()) {
         return false;
      }
      _emulatorFunctions.clearSoftwareBootRequest();
      return true;
   }

   private void silentBoot() {
      startTasksAtTheirNumbers();
      _microInstructionBanks.reset();
      _sRegisterFunctions.reset();
      _mainMemory.bootstrap();
      _priorityEncoder.assertWakeup(Task.KSEC);
      _currentTask     = Task.EMULATOR;
      _switchesTask    = false;
      _resetCyclesLeft = Processor.RESET_CYCLES;
      fetch();
   }

   private boolean holdsReset() {
      if (_resetCyclesLeft == 0) {
         return false;
      }
      _resetCyclesLeft--;
      return true;
   }

   private void completeTASK() {
      if (_switchesTask) {
         _currentTask  = _priorityEncoder.highestPriorityTask();
         _switchesTask = false;
      }
   }

   private void startTasksAtTheirNumbers() {
      for (int task = 0; task < Tasks.COUNT; task++) {
         _mpc[task] = task;
      }
   }

   public Processor(MicroInstructionMemory microInstructionMemory, ConstantMemory constantMemory, MainMemory mainMemory, SystemType systemType,
                    ControlMemoryConfiguration controlMemory, DispatchMemory dispatch) {
      _controlRAM                  = new ControlRAM(controlMemory);
      _microInstructionBanks       = new MicroInstructionBanks(microInstructionMemory, _controlRAM, controlMemory);
      _ramRelatedFunctions         = new RAMRelatedFunctions(_controlRAM, _microInstructionBanks);
      _sRegisterFunctions          = new SRegisterFunctions(controlMemory);
      _constantMemory              = constantMemory;
      _bus                         = new Bus();
      _alu                         = new ALU();
      _shifter                     = new Shifter();
      _addressModifier             = new AddressModifier();
      _emulatorFunctions           = new EmulatorFunctions(_sRegisterFunctions, dispatch);
      _noDeviceFunctions           = new NoDeviceFunctions();
      _mainMemory                  = mainMemory;
      _systemType                  = systemType;
      _memoryInterface             = systemType.newMemoryInterface(mainMemory);
      _registers                   = new Registers();
      _taskAnswers                 = new TaskAnswers();
      _onDeck                      = null;
      _priorityEncoder             = new PriorityEncoder();
      _currentTask                 = Task.EMULATOR;
      _onDeckTask                  = Task.EMULATOR;
      _onDeckAddress               = 0;
      _switchesTask                = false;
      _stoppedSystemClockThisCycle = false;
      _resetCyclesLeft             = 0;
      _noClockStopObserver         = new NoClockStopObserver();
      _clockStopObserver           = _noClockStopObserver;
      _halted                      = false;
      _haltReason                  = "";
      for (int task = 0; task < Tasks.COUNT; task++) {
         _taskSpecificFunctions[task] = _noDeviceFunctions;
         _ramRelated[task]            = false;
      }
      connectRAMRelated(Task.EMULATOR, _emulatorFunctions);
      startTasksAtTheirNumbers();
      fetch();
   }

   public void dispose() {
      if (_memoryInterface != null) {
         _memoryInterface.dispose();
      }
   }

   public final Registers registers() {
      return _registers;
   }

   public final Registers loadableRegisters() {
      return _registers;
   }

   public final ControlRAM controlRAM() {
      return _controlRAM;
   }

   public final MicroInstructionBank bank(Task task) {
      return _microInstructionBanks.bank(task);
   }

   public final short resetModeRegister() {
      return _microInstructionBanks.resetModeRegister();
   }

   public final MemoryInterface memoryInterface() {
      return _memoryInterface;
   }

   public final int mpc(Task task) {
      return _mpc[task.getValue()];
   }

   public final Task currentTask() {
      return _currentTask;
   }

   public final Task onDeckTask() {
      return _onDeckTask;
   }

   public final int onDeckAddress() {
      return _onDeckAddress;
   }

   public final boolean hasWakeup(Task task) {
      return _priorityEncoder.hasWakeup(task);
   }

   public final void connect(Task task, TaskSpecificFunctions functions) {
      _taskSpecificFunctions[task.getValue()] = functions;
   }

   public final void connectRAMRelated(Task task, TaskSpecificFunctions functions) {
      connect(task, functions);
      _ramRelated[task.getValue()] = true;
   }

   public final TaskSpecificFunctions taskSpecificFunctions(Task task) {
      return _taskSpecificFunctions[task.getValue()];
   }

   public final void connectEthernet(EthernetInterface ethernet) {
      _emulatorFunctions.connectEthernet(ethernet);
   }

   public final void connectSIOBoard(SIOBoard board) {
      _emulatorFunctions.connectSIOBoard(board);
   }

   public final void connectMouse(Mouse mouse) {
      _bus.connectMouse(mouse);
   }

   public final void connectClockStopObserver(ClockStopObserver observer) {
      _clockStopObserver = observer;
   }

   public final PriorityEncoder priorityEncoder() {
      return _priorityEncoder;
   }

   public final boolean isHalted() {
      return _halted;
   }

   public final boolean stoppedSystemClockThisCycle() {
      return _stoppedSystemClockThisCycle;
   }

   public final String haltReason() {
      return _haltReason;
   }

   public final void cycle() {
      if (_halted) {
         return;
      }
      final MicroInstruction instruction      = _onDeck;
      final Task             executingTask    = _onDeckTask;
      final int              executingAddress = _onDeckAddress;
      final Task             fetchingTask     = _currentTask;
      _stoppedSystemClockThisCycle = false;
      _memoryInterface.cycle();
      if (holdsReset()) {
         return;
      }
      if (_ramRelatedFunctions.stopsNextCycle()) {
         _ramRelatedFunctions.consumeNextCycleStop();
         _stoppedSystemClockThisCycle = true;
         completeTASK();
         return;
      }
      taskSpecificFunctions(executingTask).executing();
      if (isSuspended(instruction)) {
         _stoppedSystemClockThisCycle = true;
         spendClockStopInMemoryWait(executingTask);
         return;
      }
      askTask(instruction, executingTask);
      if (haltsAt(instruction, executingTask)) {
         return;
      }
      completeSWMODE(executingTask);
      final boolean softwareBoot = takesSoftwareBoot(executingTask);
      fetch();
      final int modifier = execute(instruction, executingTask, executingAddress);
      _switchesTask = instruction.switchesTask();
      if (softwareBoot) {
         silentBoot();
      }
      _mpc[fetchingTask.getValue()] |= modifier;
      if (_onDeckTask != executingTask) {
         taskSpecificFunctions(_onDeckTask).switchedTo();
      }
      if (!_ramRelatedFunctions.stopsNextCycle()) {
         completeTASK();
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("registers");
      _registers.saveTo(writer);
      writer.closeSection();
      writer.openSection("control RAM");
      _controlRAM.saveTo(writer);
      writer.closeSection();
      writer.openSection("microinstruction banks");
      _microInstructionBanks.saveTo(writer);
      writer.closeSection();
      writer.openSection("RAM-related functions");
      _ramRelatedFunctions.saveTo(writer);
      writer.closeSection();
      writer.openSection("S register functions");
      _sRegisterFunctions.saveTo(writer);
      writer.closeSection();
      writer.openSection("emulator functions");
      _emulatorFunctions.saveTo(writer);
      writer.closeSection();
      writer.openSection("memory interface");
      _memoryInterface.saveTo(writer);
      writer.closeSection();
      writer.openSection("priority encoder");
      _priorityEncoder.saveTo(writer);
      writer.closeSection();
      writer.openBlock("MPC");
      for (int task = 0; task < Tasks.COUNT; task++) {
         writer.appendWord(Word16.fromInt(_mpc[task]));
      }
      writer.closeBlock();
      writer.writeInt("currentTask", _currentTask.getValue());
      writer.writeInt("onDeckTask", _onDeckTask.getValue());
      writer.writeInt("onDeckAddress", _onDeckAddress);
      writer.writeBool("switchesTask", _switchesTask);
      writer.writeInt("resetCyclesLeft", _resetCyclesLeft);
      writer.writeBool("halted", _halted);
      writer.writeText("haltReason", _haltReason);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("registers");
      _registers.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("control RAM");
      _controlRAM.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("microinstruction banks");
      _microInstructionBanks.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("RAM-related functions");
      _ramRelatedFunctions.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("S register functions");
      _sRegisterFunctions.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("emulator functions");
      _emulatorFunctions.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("memory interface");
      _memoryInterface.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("priority encoder");
      _priorityEncoder.restoreFrom(reader);
      reader.closeSection();
      reader.openBlock("MPC", Tasks.COUNT);
      for (int task = 0; task < Tasks.COUNT; task++) {
         _mpc[task] = reader.nextWord(Word16.fromInt(_mpc[task])) & 0xFFFF;
      }
      reader.closeBlock();
      _currentTask     = Task.forValue(reader.readInt("currentTask", _currentTask.getValue()));
      _onDeckTask      = Task.forValue(reader.readInt("onDeckTask", _onDeckTask.getValue()));
      _onDeckAddress   = reader.readInt("onDeckAddress", _onDeckAddress);
      _onDeck          = _microInstructionBanks.read(_onDeckTask, _onDeckAddress);
      _switchesTask    = reader.readBool("switchesTask", _switchesTask);
      _resetCyclesLeft = reader.readInt("resetCyclesLeft", _resetCyclesLeft);
      _halted          = reader.readBool("halted", _halted);
      _haltReason      = reader.readText("haltReason", _haltReason);
   }

}
