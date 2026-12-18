package com.consultar.altoalan.cpu;

import com.consultar.altoalan.memory.MainMemory;
import com.consultar.altoalan.memory.MemoryInterface;
import com.consultar.altoalan.words.Word16;

public class Processor {

   private static final BusSource FIRST_MASKED_SOURCE = BusSource.TASK_SPECIFIC_4;

   private final OneKRAMConfiguration _oneKRAMConfiguration;
   private ControlRAM                 _controlRAM;
   private MicroInstructionBanks      _microInstructionBanks;
   private RAMRelatedFunctions        _ramRelatedFunctions;
   private final ConstantMemory       _constantMemory;
   private Bus                        _bus;
   private final ALU                  _alu;
   private final Shifter              _shifter;
   private final AddressModifier      _addressModifier;
   private EmulatorFunctions          _emulatorFunctions;
   private UnemulatedFunctions        _unemulatedFunctions;
   private TaskSpecificFunctions[]    _taskSpecificFunctions = new TaskSpecificFunctions[16];
   private final MainMemory           _mainMemory;
   private final AltoIIXMSystemType   _altoIIXM;
   private SystemType                 _systemType;
   private MemoryInterface            _memoryInterface;
   private Registers                  _registers;
   private MicroInstruction           _onDeck;
   private int[]                      _mpc                   = new int[16];
   private PriorityEncoder            _priorityEncoder;
   private Task                       _currentTask;
   private Task                       _onDeckTask;
   private int                        _onDeckAddress;
   private Task                       _lastExecutedTask;
   private NoClockStopObserver        _noClockStopObserver;
   private ClockStopObserver          _clockStopObserver;

   private void refuseUnemulated(final MicroInstruction instruction, Task task) {
      if (!taskSpecificFunctions(task).isEmulated(instruction)) {
         throw new RuntimeException(new UnemulatedFunctionRefusal(taskSpecificFunctions(task), task, _onDeckAddress).message(instruction));
      }
   }

   private boolean isSuspended(final MicroInstruction instruction) {
      if (instruction.f1() == SpecialFunction1.LOAD_MAR) {
         return !_memoryInterface.isReadyForMAR();
      }
      if (waitsForReadMD(instruction)) {
         return !_memoryInterface.isReadyForReadMD();
      }
      if (loadsMD(instruction)) {
         return !_memoryInterface.isReadyForLoadMD();
      }
      return false;
   }

   private void reportMemoryWaitDuringClockStop(final MicroInstruction instruction, Task task) {
      if (isSuspended(instruction)) {
         _clockStopObserver.clockStopCoincidesWithMemoryWait(task, _onDeckAddress);
      }
   }

   private boolean readsMD(final MicroInstruction instruction) {
      return instruction.bs() == BusSource.READ_MD && !instruction.readsConstant();
   }

   private boolean waitsForReadMD(final MicroInstruction instruction) {
      return readsMD(instruction) || (loadsMD(instruction) && instruction.bs() == BusSource.READ_MD);
   }

   private boolean loadsMD(final MicroInstruction instruction) {
      return instruction.f2() == SpecialFunction2.LOAD_MD && instruction.f1() != SpecialFunction1.LOAD_MAR;
   }

   private void fetch() {
      _onDeckAddress                = _mpc[_currentTask.getValue()];
      _onDeck                       = _microInstructionBanks.read(_currentTask, _onDeckAddress);
      _onDeckTask                   = _currentTask;
      _mpc[_currentTask.getValue()] = _onDeck.next();
   }

   private boolean switchesTask(final MicroInstruction instruction, Task task) {
      return instruction.f1() == SpecialFunction1.TASK && task == _lastExecutedTask;
   }

   private boolean usesRAMRelatedFunctions(Task task) {
      return task == Task.EMULATOR;
   }

   private short bus(final MicroInstruction instruction, Task task) {
      final short word = gatedSources(instruction, task);
      if (!instruction.hasTaskSpecificF1()) {
         return word;
      }
      return Word16.fromInt(word & 0xFFFF & (taskSpecificFunctions(task).f1BusSource(instruction) & 0xFFFF));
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

   private short completeRDRAM(short busWord, Task task, int address) {
      if (!usesRAMRelatedFunctions(task)) {
         return busWord;
      }
      return _ramRelatedFunctions.completeRDRAM(busWord, address);
   }

   private void completeWRTRAM(short aluWord, Task task) {
      if (usesRAMRelatedFunctions(task)) {
         _ramRelatedFunctions.completeWRTRAM(_registers.m(), aluWord);
      }
   }

   private short busSource(final MicroInstruction instruction, Task task) {
      if (readsMD(instruction)) {
         return _memoryInterface.readMD();
      }
      if (instruction.hasTaskSpecificBS()) {
         return taskSpecificFunctions(task).executeBS(instruction, _registers);
      }
      if (instruction.bs() == BusSource.READ_DISP) {
         return _emulatorFunctions.disp(_registers.ir());
      }
      return _bus.drive(instruction.bs(), _registers.r(rsel(instruction, task)));
   }

   private short constant(final MicroInstruction instruction) {
      return _constantMemory.read(instruction.constantAddress());
   }

   private int rsel(final MicroInstruction instruction, Task task) {
      return taskSpecificFunctions(task).rsel(instruction, _registers);
   }

   private ALUOutput alu(final MicroInstruction instruction, short busWord) {
      return _alu.execute(instruction.aluf(), busWord, _registers.t(), _registers.skip());
   }

   private void loadR(final MicroInstruction instruction, short shifterOutput, Task task) {
      if (instruction.bs() == BusSource.LOAD_R && !instruction.readsConstant() && !taskSpecificFunctions(task).replacesLoadR(instruction)) {
         _registers.loadR(rsel(instruction, task), shifterOutput);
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
      if (instruction.f1() == SpecialFunction1.LOAD_MAR) {
         _memoryInterface.loadMAR(aluWord, task, instruction.f2() == SpecialFunction2.LOAD_MD);
      }
   }

   private void store(final MicroInstruction instruction, short busWord) {
      if (loadsMD(instruction)) {
         _memoryInterface.loadMD(busWord);
      }
   }

   private void block(final MicroInstruction instruction, Task task) {
      if (_systemType.blocks(instruction, task)) {
         taskSpecificFunctions(task).block();
      }
   }

   private void executeF1(final MicroInstruction instruction, short busWord, Task task) {
      if (usesRAMRelatedFunctions(task) && RAMRelatedFunctions.isRAMRelated(instruction.f1())) {
         _ramRelatedFunctions.executeF1(instruction.f1(), busWord);
         return;
      }
      executeTaskSpecificF1(instruction, busWord, task);
   }

   private void executeTaskSpecificF1(final MicroInstruction instruction, short busWord, Task task) {
      if (instruction.hasTaskSpecificF1()) {
         taskSpecificFunctions(task).executeF1(instruction.f1(), busWord);
      }
   }

   private int nextModifier(final MicroInstruction instruction, short busWord, short shifterOutput, Task task) {
      if (!instruction.hasTaskSpecificF2()) {
         return _addressModifier.modify(instruction.f2(), busWord, shifterOutput, _registers.aluc0());
      }
      return taskSpecificFunctions(task).executeF2(instruction, busWord, _registers);
   }

   private int execute(final MicroInstruction instruction, Task task, int address) {
      final short     busWord       = completeRDRAM(bus(instruction, task), task, address);
      final ALUOutput aluOutput     = alu(instruction, busWord);
      final short     shifterOutput = _shifter.shift(instruction.f1(), _registers.l());
      completeWRTRAM(aluOutput.word(), task);
      executeF1(instruction, busWord, task);
      final int modifier = nextModifier(instruction, busWord, shifterOutput, task);
      loadR(instruction, shifterOutput, task);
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
      _emulatorFunctions.resetSRegisterBank();
      _mainMemory.resetBankRegisters();
      _priorityEncoder.assertWakeup(Task.KSEC);
      fetch();
   }

   private void startTasksAtTheirNumbers() {
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _mpc[task] = task;
      }
   }

   public Processor(MicroInstructionMemory microInstructionMemory, ConstantMemory constantMemory, MainMemory mainMemory) {
      _oneKRAMConfiguration  = new OneKRAMConfiguration();
      _controlRAM            = new ControlRAM(_oneKRAMConfiguration);
      _microInstructionBanks = new MicroInstructionBanks(microInstructionMemory, _controlRAM, _oneKRAMConfiguration);
      _ramRelatedFunctions   = new RAMRelatedFunctions(_controlRAM, _microInstructionBanks);
      _constantMemory        = constantMemory;
      _bus                   = new Bus();
      _alu                   = new ALU();
      _shifter               = new Shifter();
      _addressModifier       = new AddressModifier();
      _emulatorFunctions     = new EmulatorFunctions(_oneKRAMConfiguration);
      _unemulatedFunctions   = new UnemulatedFunctions();
      _mainMemory            = mainMemory;
      _altoIIXM              = new AltoIIXMSystemType();
      _systemType            = _altoIIXM;
      _memoryInterface       = _altoIIXM.newMemoryInterface(mainMemory);
      _registers             = new Registers();
      _onDeck                = null;
      _priorityEncoder       = new PriorityEncoder();
      _currentTask           = Task.EMULATOR;
      _onDeckTask            = Task.EMULATOR;
      _onDeckAddress         = 0;
      _lastExecutedTask      = Task.EMULATOR;
      _noClockStopObserver   = new NoClockStopObserver();
      _clockStopObserver     = _noClockStopObserver;
      for (int task = 0; task < PriorityEncoder.TASK_COUNT; task++) {
         _taskSpecificFunctions[task] = _unemulatedFunctions;
      }
      _taskSpecificFunctions[Task.EMULATOR.getValue()] = _emulatorFunctions;
      startTasksAtTheirNumbers();
      fetch();
   }

   public void dispose() {
      if (_memoryInterface != null) {
         _memoryInterface.dispose();
      }
   }

   public final void configureSystemType(SystemType systemType) {
      if (_memoryInterface != null) {
         _memoryInterface.dispose();
      }
      _memoryInterface = systemType.newMemoryInterface(_mainMemory);
      _systemType      = systemType;
   }

   public final void configureControlMemory(ControlMemoryConfiguration configuration) {
      _controlRAM.configure(configuration);
      _microInstructionBanks.configure(configuration);
      _emulatorFunctions.configure(configuration);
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

   public final TaskSpecificFunctions taskSpecificFunctions(Task task) {
      return _taskSpecificFunctions[task.getValue()];
   }

   public final void connectEthernet(EthernetInterface ethernet) {
      _emulatorFunctions.connectEthernet(ethernet);
   }

   public final void configureDispatchPROM(DispatchMemory dispatch) {
      _emulatorFunctions.configureDispatchPROM(dispatch);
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

   public final void assertWakeup(Task task) {
      _priorityEncoder.assertWakeup(task);
   }

   public final void removeWakeup(Task task) {
      _priorityEncoder.removeWakeup(task);
   }

   public final void cycle() {
      final MicroInstruction instruction      = _onDeck;
      final Task             executingTask    = _onDeckTask;
      final int              executingAddress = _onDeckAddress;
      final Task             fetchingTask     = _currentTask;
      _memoryInterface.cycle();
      if (_ramRelatedFunctions.takesSystemClockStop()) {
         reportMemoryWaitDuringClockStop(instruction, executingTask);
         return;
      }
      refuseUnemulated(instruction, executingTask);
      taskSpecificFunctions(executingTask).executing();
      if (isSuspended(instruction)) {
         return;
      }
      completeSWMODE(executingTask);
      final boolean softwareBoot = takesSoftwareBoot(executingTask);
      fetch();
      final int modifier = execute(instruction, executingTask, executingAddress);
      if (softwareBoot) {
         silentBoot();
      }
      _mpc[fetchingTask.getValue()] |= modifier;
      if (_onDeckTask != executingTask) {
         taskSpecificFunctions(_onDeckTask).switchedTo();
      }
      if (switchesTask(instruction, executingTask)) {
         _currentTask = _priorityEncoder.highestPriorityTask();
      }
      _lastExecutedTask = executingTask;
   }

}
