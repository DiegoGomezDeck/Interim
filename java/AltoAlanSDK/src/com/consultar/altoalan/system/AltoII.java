package com.consultar.altoalan.system;

import com.consultar.altoalan.cpu.ClockStopObserver;
import com.consultar.altoalan.cpu.ConstantMemory;
import com.consultar.altoalan.cpu.ControlMemoryConfiguration;
import com.consultar.altoalan.cpu.DispatchMemory;
import com.consultar.altoalan.cpu.MicroInstructionMemory;
import com.consultar.altoalan.cpu.Mouse;
import com.consultar.altoalan.cpu.Processor;
import com.consultar.altoalan.cpu.Registers;
import com.consultar.altoalan.cpu.SystemType;
import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.cpu.TaskSpecificFunctions;
import com.consultar.altoalan.disk.DiskController;
import com.consultar.altoalan.disk.DiskPack;
import com.consultar.altoalan.disk.DiskUnit;
import com.consultar.altoalan.disk.KSECFunctions;
import com.consultar.altoalan.disk.KWDFunctions;
import com.consultar.altoalan.display.CURTFunctions;
import com.consultar.altoalan.display.DHTFunctions;
import com.consultar.altoalan.display.DVTFunctions;
import com.consultar.altoalan.display.DWTFunctions;
import com.consultar.altoalan.display.DisplayController;
import com.consultar.altoalan.display.FrameBuffer;
import com.consultar.altoalan.display.MRTFunctions;
import com.consultar.altoalan.ethernet.EthernetController;
import com.consultar.altoalan.ethernet.EthernetFunctions;
import com.consultar.altoalan.ethernet.PacketEncapsulation;
import com.consultar.altoalan.memory.MainMemory;
import com.consultar.altoalan.timing.CycleClock;
import com.consultar.altoalan.timing.Scheduler;

public class AltoII {

   private final MainMemory   _mainMemory;
   private Processor          _processor;
   private Scheduler          _scheduler;
   private DiskController     _diskController;
   private KSECFunctions      _ksecFunctions;
   private KWDFunctions       _kwdFunctions;
   private EthernetController _ethernetController;
   private EthernetFunctions  _ethernetFunctions;
   private DisplayController  _displayController;
   private DWTFunctions       _dwtFunctions;
   private DHTFunctions       _dhtFunctions;
   private DVTFunctions       _dvtFunctions;
   private CURTFunctions      _curtFunctions;
   private MRTFunctions       _mrtFunctions;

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
      _diskController.reset();
      _ethernetController.reset();
      _displayController.reset();
   }

   public static final int DEFAULT_HOST_ADDRESS = 042;

   public AltoII(MicroInstructionMemory microInstructionMemory, ConstantMemory constantMemory, MainMemory mainMemory, int hostAddress) {
      _mainMemory         = mainMemory;
      _processor          = new Processor(microInstructionMemory, constantMemory, mainMemory);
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
      connectDevices();
   }

   public final void configureControlMemory(ControlMemoryConfiguration configuration) {
      _processor.configureControlMemory(configuration);
   }

   public final void configureSystemType(SystemType systemType) {
      _processor.configureSystemType(systemType);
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

   public final TaskSpecificFunctions taskSpecificFunctions(Task task) {
      return _processor.taskSpecificFunctions(task);
   }

   public final void configureDispatchPROM(DispatchMemory dispatch) {
      _processor.configureDispatchPROM(dispatch);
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

   public final void cycle() {
      _processor.cycle();
      _scheduler.cycle();
   }

   public void dispose() {
   }

}
