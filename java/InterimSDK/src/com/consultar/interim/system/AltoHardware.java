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
import com.consultar.interim.display.CURTFunctions;
import com.consultar.interim.display.DHTFunctions;
import com.consultar.interim.display.DVTFunctions;
import com.consultar.interim.display.DWTFunctions;
import com.consultar.interim.display.DisplayController;
import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.display.MRTFunctions;
import com.consultar.interim.dover.ContrAltoScanLineTiming;
import com.consultar.interim.dover.DoverEngine;
import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.TTLROSAdapter;
import com.consultar.interim.ethernet.EthernetController;
import com.consultar.interim.ethernet.EthernetFunctions;
import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.ethernet.PacketEncapsulation;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.orbit.JumperedROSCable;
import com.consultar.interim.orbit.OrbitController;
import com.consultar.interim.orbit.OrbitFunctions;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.CycleClock;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.trident.TridentController;
import com.consultar.interim.trident.TridentInputFunctions;
import com.consultar.interim.trident.TridentOutputFunctions;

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
   private TridentController         _tridentController;
   private TridentOutputFunctions    _tridentOutputFunctions;
   private TridentInputFunctions     _tridentInputFunctions;
   private ContrAltoScanLineTiming   _scanLineTiming;
   private DoverEngine               _doverEngine;
   private TTLROSAdapter             _rosAdapter;
   private JumperedROSCable          _jumperedROSCable;
   private OrbitController           _orbitController;
   private OrbitFunctions            _orbitFunctions;
   private ScheduledEvents           _events;
   private final boolean             _tridentBoard;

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
      _diskController.addEventsTo(_events);
      _ethernetController.addEventsTo(_events);
      _displayController.addEventsTo(_events);
      _tridentController.addEventsTo(_events);
      _orbitController.addEventsTo(_events);
      _rosAdapter.addEventsTo(_events);
      _diskController.reset();
      _ethernetController.reset();
      _displayController.reset();
   }

   private void connectTridentBoard() {
      _processor.connectRAMRelated(Task.TRIDENT_OUTPUT, _tridentOutputFunctions);
      _processor.connectRAMRelated(Task.TRIDENT_INPUT, _tridentInputFunctions);
      _processor.connectSIOBoard(_tridentController);
      _tridentController.reset();
   }

   public static final int DEFAULT_HOST_ADDRESS = 042;

   public AltoHardware(MicroInstructionMemory microInstructionMemory, ConstantMemory constantMemory, MainMemory mainMemory, SystemType systemType,
                       ControlMemoryConfiguration controlMemory, DispatchMemory dispatch, int hostAddress, boolean tridentBoard) {
      _mainMemory             = mainMemory;
      _processor              = new Processor(microInstructionMemory, constantMemory, mainMemory, systemType, controlMemory, dispatch);
      _partFunctions          = new PARTFunctions(_processor.priorityEncoder());
      _partWakeup             = new PriorityEncoderPARTWakeup(_processor.priorityEncoder());
      _scheduler              = new Scheduler();
      _diskController         = new DiskController(_scheduler, _processor.priorityEncoder());
      _ksecFunctions          = new KSECFunctions(_diskController);
      _kwdFunctions           = new KWDFunctions(_diskController);
      _ethernetController     = new EthernetController(_scheduler, _processor.priorityEncoder(), hostAddress);
      _ethernetFunctions      = new EthernetFunctions(_ethernetController);
      _displayController      = new DisplayController(_scheduler, _processor.priorityEncoder());
      _dwtFunctions           = new DWTFunctions(_displayController);
      _dhtFunctions           = new DHTFunctions(_displayController);
      _dvtFunctions           = new DVTFunctions(_displayController);
      _curtFunctions          = new CURTFunctions(_displayController);
      _mrtFunctions           = new MRTFunctions(_displayController);
      _tridentController      = new TridentController(_scheduler, _processor.priorityEncoder());
      _tridentOutputFunctions = new TridentOutputFunctions(_tridentController);
      _tridentInputFunctions  = new TridentInputFunctions(_tridentController);
      _scanLineTiming         = new ContrAltoScanLineTiming();
      _doverEngine            = new DoverEngine();
      _rosAdapter             = new TTLROSAdapter(_doverEngine, _scheduler, _scanLineTiming);
      _jumperedROSCable       = new JumperedROSCable();
      _orbitController        = new OrbitController(_scheduler, _processor.priorityEncoder(), _rosAdapter);
      _orbitFunctions         = new OrbitFunctions(_orbitController);
      _events                 = new ScheduledEvents();
      _tridentBoard           = tridentBoard;
      connectDevices();
      if (_tridentBoard) {
         connectTridentBoard();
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

   public final boolean hasTridentBoard() {
      return _tridentBoard;
   }

   public final void loadTridentPack(int drive, DiskPack pack) {
      _tridentController.loadPack(drive, pack);
   }

   public final void connectOrbit() {
      _processor.connectRAMRelated(Task.ORBIT, _orbitFunctions);
      _processor.connectSIOBoard(_orbitController);
      _rosAdapter.connect(_orbitController.eip());
      _orbitController.reset();
   }

   public final void connectPageSink(PageSink pageSink) {
      _doverEngine.connect(pageSink);
   }

   public final void jumperROSCable() {
      _orbitController.connectROS(_jumperedROSCable);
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
      if (_processor.stopsSystemClock()) {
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
      _processor.saveTo(writer);
      _scheduler.saveTo(writer, _events);
      _diskController.saveTo(writer);
      _ethernetController.saveTo(writer);
      _displayController.saveTo(writer);
      _tridentController.saveTo(writer);
      _orbitController.saveTo(writer);
      _rosAdapter.saveTo(writer);
      _doverEngine.saveTo(writer);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _processor.restoreFrom(reader);
      _scheduler.restoreFrom(reader, _events);
      _diskController.restoreFrom(reader);
      _ethernetController.restoreFrom(reader);
      _displayController.restoreFrom(reader);
      _tridentController.restoreFrom(reader);
      _orbitController.restoreFrom(reader);
      _rosAdapter.restoreFrom(reader);
      _doverEngine.restoreFrom(reader);
   }

   public void dispose() {
   }

}
