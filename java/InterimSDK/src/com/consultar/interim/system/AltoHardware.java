package com.consultar.interim.system;

import com.consultar.interim.cpu.ClockStopObserver;
import com.consultar.interim.cpu.ConstantMemory;
import com.consultar.interim.cpu.ControlMemoryConfiguration;
import com.consultar.interim.cpu.DispatchMemory;
import com.consultar.interim.cpu.MicroInstructionMemory;
import com.consultar.interim.cpu.Mouse;
import com.consultar.interim.cpu.PARTFunctions;
import com.consultar.interim.cpu.PriorityEncoderPARTWakeup;
import com.consultar.interim.cpu.Processor;
import com.consultar.interim.cpu.Registers;
import com.consultar.interim.cpu.SystemType;
import com.consultar.interim.cpu.TaskSpecificFunctions;
import com.consultar.interim.disk.DiskController;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.disk.KSECFunctions;
import com.consultar.interim.disk.KWDFunctions;
import com.consultar.interim.disk.SeekObserver;
import com.consultar.interim.display.CURTFunctions;
import com.consultar.interim.display.DHTFunctions;
import com.consultar.interim.display.DVTFunctions;
import com.consultar.interim.display.DWTFunctions;
import com.consultar.interim.display.DisplayController;
import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.display.MRTFunctions;
import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.SheetObserver;
import com.consultar.interim.ethernet.EthernetController;
import com.consultar.interim.ethernet.EthernetFunctions;
import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.ethernet.PacketEncapsulation;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.CycleClock;
import com.consultar.interim.timing.Scheduler;

public class AltoHardware {

   private final MainMemory          _mainMemory;
   private Processor                 _processor;
   private PARTFunctions             _partFunctions;
   private PriorityEncoderPARTWakeup _partWakeup;
   private Scheduler                 _scheduler;
   private DiskController            _diskController;
   private KSECFunctions             _ksecFunctions;
   private KWDFunctions              _kwdFunctions;
   private EthernetController        _ethernetController;
   private EthernetFunctions         _ethernetFunctions;
   private DisplayController         _displayController;
   private DWTFunctions              _dwtFunctions;
   private DHTFunctions              _dhtFunctions;
   private DVTFunctions              _dvtFunctions;
   private CURTFunctions             _curtFunctions;
   private MRTFunctions              _mrtFunctions;
   private TridentBoard              _tridentBoard;
   private OrbitBoard                _orbitBoard;
   private final AltoBoards          _boards;

   private void connectDevices() {
      _processor.connectEthernet(_ethernetController);
      _processor.connect(Task.KSEC, _ksecFunctions);
      _processor.connect(Task.KWD, _kwdFunctions);
      _processor.connect(Task.ETHER, _ethernetFunctions);
      _processor.connect(Task.DWT, _dwtFunctions);
      _processor.connect(Task.DHT, _dhtFunctions);
      _processor.connect(Task.DVT, _dvtFunctions);
      _processor.connect(Task.CURT, _curtFunctions);
      _processor.connect(Task.MRT, _mrtFunctions);
      _processor.connect(Task.PART, _partFunctions);
      _mainMemory.connectPARTWakeup(_partWakeup);
      _displayController.connectMRTWakeupObserver(_ethernetController.mrtWakeupObserver());
      _diskController.registerEvents();
      _ethernetController.registerEvents();
      _displayController.registerEvents();
      _tridentBoard.registerEvents();
      _orbitBoard.registerEvents();
      _diskController.reset();
      _ethernetController.reset();
      _displayController.reset();
   }

   public static final int DEFAULT_HOST_ADDRESS = 042;

   public AltoHardware(MicroInstructionMemory microInstructionMemory, ConstantMemory constantMemory, MainMemory mainMemory, SystemType systemType,
                       ControlMemoryConfiguration controlMemory, DispatchMemory dispatch, int hostAddress, final AltoBoards boards) {
      _mainMemory         = mainMemory;
      _processor          = new Processor(microInstructionMemory, constantMemory, mainMemory, systemType, controlMemory, dispatch);
      _partFunctions      = new PARTFunctions(_processor.priorityEncoder());
      _partWakeup         = new PriorityEncoderPARTWakeup(_processor.priorityEncoder());
      _scheduler          = new Scheduler();
      _diskController     = new DiskController(_scheduler, _processor.priorityEncoder());
      _ksecFunctions      = new KSECFunctions(_diskController);
      _kwdFunctions       = new KWDFunctions(_diskController);
      _ethernetController = new EthernetController(_scheduler, _processor.priorityEncoder(), hostAddress);
      _ethernetFunctions  = new EthernetFunctions(_ethernetController);
      _displayController  = new DisplayController(_scheduler, _processor.priorityEncoder());
      _dwtFunctions       = new DWTFunctions(_displayController);
      _dhtFunctions       = new DHTFunctions(_displayController);
      _dvtFunctions       = new DVTFunctions(_displayController);
      _curtFunctions      = new CURTFunctions(_displayController);
      _mrtFunctions       = new MRTFunctions(_displayController);
      _tridentBoard       = new TridentBoard(_scheduler, _processor.priorityEncoder());
      _orbitBoard         = new OrbitBoard(_scheduler, _processor.priorityEncoder());
      _boards             = boards;
      connectDevices();
      if (_boards.hasTrident()) {
         _tridentBoard.connectTo(_processor);
      }
      if (_boards.hasOrbit()) {
         _orbitBoard.connectTo(_processor);
      }
   }

   public final Processor processor() {
      return _processor;
   }

   public final Registers loadableRegisters() {
      return _processor.loadableRegisters();
   }

   public final MainMemory mainMemory() {
      return _mainMemory;
   }

   public final FrameBuffer frameBuffer() {
      return _displayController.frameBuffer();
   }

   public final CycleClock clock() {
      return _scheduler;
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      _diskController.loadPack(unit, pack);
   }

   public final boolean lacksBoardOf(Task task) {
      return (TridentBoard.hasTask(task) && !_boards.hasTrident()) || (OrbitBoard.hasTask(task) && !_boards.hasOrbit());
   }

   public final void loadTridentPack(int drive, DiskPack pack) {
      _tridentBoard.loadPack(drive, pack);
   }

   public final void connectPageSink(PageSink pageSink) {
      _orbitBoard.connectPageSink(pageSink);
   }

   public final void connectSeekObserver(SeekObserver observer) {
      _diskController.connect(observer);
   }

   public final void connectSheetObserver(SheetObserver observer) {
      _orbitBoard.connectSheetObserver(observer);
   }

   public final boolean isPrinting() {
      return _orbitBoard.isPrinting();
   }

   public final void jumperROSCable() {
      _orbitBoard.jumperROSCable();
   }

   public final TaskSpecificFunctions taskSpecificFunctions(Task task) {
      return _processor.taskSpecificFunctions(task);
   }

   public final void connect(Task task, TaskSpecificFunctions functions) {
      _processor.connect(task, functions);
   }

   public final void connectMouse(Mouse mouse) {
      _processor.connectMouse(mouse);
   }

   public final void connectClockStopObserver(ClockStopObserver observer) {
      _processor.connectClockStopObserver(observer);
   }

   public final void connectHostInterface(PacketEncapsulation hostInterface) {
      _ethernetController.connectHostInterface(hostInterface);
   }

   public final void connectTransceiver(EthernetTransceiver transceiver) {
      _ethernetController.connectTransceiver(transceiver);
   }

   public final boolean isHalted() {
      return _processor.isHalted();
   }

   public final String haltReason() {
      return _processor.haltReason();
   }

   public final void cycle() {
      if (isHalted()) {
         return;
      }
      _processor.cycle();
      if (_processor.stoppedSystemClockThisCycle()) {
         _diskController.stopKSYSCLK();
      }
      if (!isHalted()) {
         _scheduler.cycle();
      }
   }

   public final void run(int cycles) {
      for (int ran = 0; ran < cycles && !isHalted(); ran++) {
         cycle();
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("processor");
      _processor.saveTo(writer);
      writer.closeSection();
      writer.openSection("scheduler");
      _scheduler.saveTo(writer);
      writer.closeSection();
      writer.openSection("disk");
      _diskController.saveTo(writer);
      writer.closeSection();
      writer.openSection("Ethernet");
      _ethernetController.saveTo(writer);
      writer.closeSection();
      writer.openSection("display");
      _displayController.saveTo(writer);
      writer.closeSection();
      _tridentBoard.saveTo(writer);
      _orbitBoard.saveTo(writer);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("processor");
      _processor.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("scheduler");
      _scheduler.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("disk");
      _diskController.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("Ethernet");
      _ethernetController.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("display");
      _displayController.restoreFrom(reader);
      reader.closeSection();
      _tridentBoard.restoreFrom(reader);
      _orbitBoard.restoreFrom(reader);
   }

   public void dispose() {
   }

}
