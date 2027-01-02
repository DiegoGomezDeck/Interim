package com.consultar.interim.system;

import com.consultar.interim.audio.AudioDAC;
import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.cpu.ConstantROM;
import com.consultar.interim.cpu.ControlMemoryConfiguration;
import com.consultar.interim.cpu.DispatchPROM;
import com.consultar.interim.cpu.MicroInstructionROM;
import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.disk.SeekObserver;
import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.SheetObserver;
import com.consultar.interim.ethernet.EthernetStation;
import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.ethernet.PacketEncapsulation;
import com.consultar.interim.input.InputDevices;
import com.consultar.interim.input.PacedInput;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.utilityport.UtilityPort;
import com.consultar.interim.utilityport.UtilityPortDevice;

public class Alto implements EthernetStation {

   private static final int ONE_CYCLE = 1;

   private final MicroInstructionROM _microcode;
   private final ConstantROM         _constants;
   private final DispatchPROM        _dispatch;
   private final InputDevices        _devices;
   private PacedInput                _input;
   private UtilityPort               _utilityPort;
   private AudioDAC                  _dac;
   private final MainMemory          _mainMemory;
   private AltoHardware              _machine;

   public Alto(PROMImages proms, AltoSystem system, ControlMemoryConfiguration controlMemory, int hostAddress, final AltoBoards boards) {
      _microcode   = new MicroInstructionROM(proms, system.microcodePROMs());
      _constants   = new ConstantROM(proms, system.constantPROMs());
      _dispatch    = new DispatchPROM(proms, system.dispatchPROMChip());
      _devices     = system.newInputDevices();
      _input       = new PacedInput(_devices);
      _utilityPort = new UtilityPort(_devices);
      _dac         = new AudioDAC(_utilityPort);
      _mainMemory  = system.newMainMemory(_dac);
      _machine     = new AltoHardware(_microcode, _constants, _mainMemory, system.systemType(), controlMemory, _dispatch, hostAddress, boards);
      _machine.connectMouse(_devices.mouse());
   }

   public void dispose() {
      if (_mainMemory != null) {
         _mainMemory.dispose();
      }
      if (_devices != null) {
         _devices.dispose();
      }
   }

   public final AltoHardware machine() {
      return _machine;
   }

   public final InputDevices devices() {
      return _devices;
   }

   public final PacedInput input() {
      return _input;
   }

   public final MainMemory mainMemory() {
      return _mainMemory;
   }

   public final FrameBuffer frameBuffer() {
      return _machine.frameBuffer();
   }

   public final void connectHostInterface(PacketEncapsulation hostInterface) {
      _machine.connectHostInterface(hostInterface);
   }

   @Override
   public void plugInto(EthernetTransceiver transceiver) {
      _machine.connectTransceiver(transceiver);
   }

   public final void connectAudioSink(AudioSink sink) {
      _dac.connect(sink, _machine.clock());
   }

   public final void plugIntoUtilityPort(UtilityPortDevice device) {
      _utilityPort.plug(device, _machine.clock());
   }

   public final void connectPageSink(PageSink pageSink) {
      _machine.connectPageSink(pageSink);
   }

   public final void connectSeekObserver(SeekObserver observer) {
      _machine.connectSeekObserver(observer);
   }

   public final void connectSheetObserver(SheetObserver observer) {
      _machine.connectSheetObserver(observer);
   }

   public final boolean isPrinting() {
      return _machine.isPrinting();
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      _machine.loadPack(unit, pack);
   }

   public final void loadTridentPack(int drive, DiskPack pack) {
      _machine.loadTridentPack(drive, pack);
   }

   @Override
   public void cycle() {
      run(Alto.ONE_CYCLE);
   }

   public final void run(int cycles) {
      _input.run(_machine, cycles);
   }

   @Override
   public long cycles() {
      return _machine.clock().cycles();
   }

   @Override
   public boolean isHalted() {
      return _machine.isHalted();
   }

   public final String haltReason() {
      return _machine.haltReason();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("main memory");
      _mainMemory.saveTo(writer);
      writer.closeSection();
      writer.openSection("input devices");
      _devices.saveTo(writer);
      writer.closeSection();
      writer.openSection("paced input");
      _input.saveTo(writer);
      writer.closeSection();
      _machine.saveTo(writer);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("main memory");
      _mainMemory.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("input devices");
      _devices.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("paced input");
      _input.restoreFrom(reader);
      reader.closeSection();
      _machine.restoreFrom(reader);
   }

}
