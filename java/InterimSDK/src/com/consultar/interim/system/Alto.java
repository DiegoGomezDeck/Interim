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
import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.dover.PageSink;
import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.ethernet.PacketEncapsulation;
import com.consultar.interim.input.InputDevices;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class Alto {

   private final MicroInstructionROM _microcode;
   private final ConstantROM         _constants;
   private final DispatchPROM        _dispatch;
   private final InputDevices        _devices;
   private AudioDAC                  _dac;
   private final MainMemory          _mainMemory;
   private AltoHardware              _machine;

   public Alto(PROMImages proms, AltoSystem system, ControlMemoryConfiguration controlMemory, int hostAddress, boolean tridentBoard) {
      _microcode  = new MicroInstructionROM(proms, system.microcodePROMs());
      _constants  = new ConstantROM(proms, system.constantPROMs());
      _dispatch   = new DispatchPROM(proms, system.dispatchPROMChip());
      _devices    = system.newInputDevices();
      _dac        = new AudioDAC(_devices);
      _mainMemory = system.newMainMemory(_dac);
      _machine    = new AltoHardware(_microcode, _constants, _mainMemory, system.systemType(), controlMemory, _dispatch, hostAddress, tridentBoard);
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

   public final MainMemory mainMemory() {
      return _mainMemory;
   }

   public final FrameBuffer frameBuffer() {
      return _machine.frameBuffer();
   }

   public final void connectHostInterface(PacketEncapsulation hostInterface) {
      _machine.connectHostInterface(hostInterface);
   }

   public final void connectTransceiver(EthernetTransceiver transceiver) {
      _machine.connectTransceiver(transceiver);
   }

   public final void connectAudioSink(AudioSink sink) {
      _dac.connect(sink, _machine.clock());
   }

   public final void connectOrbit() {
      _machine.connectOrbit();
   }

   public final void connectPageSink(PageSink pageSink) {
      _machine.connectPageSink(pageSink);
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      _machine.loadPack(unit, pack);
   }

   public final void loadTridentPack(int drive, DiskPack pack) {
      _machine.loadTridentPack(drive, pack);
   }

   public final void run(int cycles) {
      _machine.run(cycles);
   }

   public final long cycles() {
      return _machine.clock().cycles();
   }

   public final boolean isHalted() {
      return _machine.isHalted();
   }

   public final String haltReason() {
      return _machine.haltReason();
   }

   public final void saveTo(SnapshotWriter writer) {
      _mainMemory.saveTo(writer);
      _devices.saveTo(writer);
      _machine.saveTo(writer);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _mainMemory.restoreFrom(reader);
      _devices.restoreFrom(reader);
      _machine.restoreFrom(reader);
   }

}
