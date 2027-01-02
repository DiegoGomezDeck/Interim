package com.consultar.interim.host.session;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.audio.NoAudioSink;
import com.consultar.interim.cpu.ControlMemoryConfiguration;
import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.dover.PrintedPage;
import com.consultar.interim.ethernet.EthernetTransceiver;
import com.consultar.interim.host.activity.CableActivity;
import com.consultar.interim.host.hardwaresound.HardwareNoise;
import com.consultar.interim.host.hardwaresound.HardwareNoiseSink;
import com.consultar.interim.host.hardwaresound.NoHardwareNoiseSink;
import com.consultar.interim.host.hardwaresound.SeekNoises;
import com.consultar.interim.host.hardwaresound.SheetNoises;
import com.consultar.interim.host.hytype.HyTypePrinter;
import com.consultar.interim.host.hytype.HyTypeWork;
import com.consultar.interim.host.input.HostPointer;
import com.consultar.interim.host.room.CycledMachine;
import com.consultar.interim.host.room.FocusableMachine;
import com.consultar.interim.host.room.SteppedMachine;
import com.consultar.interim.host.screen.AltoScreen;
import com.consultar.interim.input.AltoKey;
import com.consultar.interim.input.PacedInput;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.system.AltoBoards;
import com.consultar.interim.system.AltoHardware;
import com.consultar.interim.system.AltoSystem;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class InterimSession implements FocusableMachine, SteppedMachine, CycledMachine {

   private final PROMImages                 _proms;
   private final AltoSystem                 _system;
   private final ControlMemoryConfiguration _controlMemory;
   private final int                        _hostAddress;
   private final AltoBoards                 _boards;
   private PoweredAlto                      _powered;
   private PoweredScreen                    _screen;
   private ArrayList<AltoKey>               _bootKeys;
   private TreeMap<DiskUnit, DiskPack>      _packs;
   private TreeMap<Integer, DiskPack>       _tridentPacks;
   private NoAudioSink                      _noAudioSink;
   private AudioSink                        _audioSink;
   private boolean                          _hasAudioDAC;
   private boolean                          _hasLoudspeaker;
   private NoHardwareNoiseSink              _noNoises;
   private HardwareNoiseSink                _noises;
   private SeekNoises                       _seekNoises;
   private SheetNoises                      _sheetNoises;
   private HyTypePrinter                    _hyTypePrinter;
   private final HyTypeWork                 _noTyping;
   private NoEthernetCable                  _noCable;
   private final CableActivity              _silence;
   private EthernetCable                    _cable;
   private PoweredTransceiver               _transceiver;
   private PrintTray                        _printTray;
   private PageQueue                        _printedPages;
   private final InterimSessionHost         _host;
   private boolean                          _isOff;
   private boolean                          _haltedAtFrameStart;
   private double                           _frameStartMillis;

   private PoweredAlto coldAlto() {
      return new PoweredAlto(_proms, _system, _controlMemory, _hostAddress, _boards);
   }

   private void startCold() {
      final PoweredAlto cold = coldAlto();
      connect(cold);
      _screen.show(cold.screen());
      if (_powered != null) {
         _powered.dispose();
      }
      _powered = cold;
   }

   private void connect(PoweredAlto powered) {
      for (final Map.Entry<DiskUnit, DiskPack> unitAndPack : _packs.entrySet()) {
         final DiskUnit unit = unitAndPack.getKey();
         final DiskPack pack = unitAndPack.getValue();
         powered.loadPack(unit, pack);
      }
      for (final Map.Entry<Integer, DiskPack> driveAndPack : _tridentPacks.entrySet()) {
         final int      drive = driveAndPack.getKey();
         final DiskPack pack  = driveAndPack.getValue();
         powered.loadTridentPack(drive, pack);
      }
      connectSoundOf(powered);
      powered.alto().connectSeekObserver(_seekNoises);
      powered.alto().connectSheetObserver(_sheetNoises);
      if (_hasLoudspeaker) {
         powered.plugLoudspeaker();
      }
      if (_hyTypePrinter != null) {
         plugHyTypePrinterInto(powered);
      }
      powered.alto().connectPageSink(_printedPages);
      powered.alto().connectHostInterface(_cable);
      if (_transceiver != null) {
         powered.alto().plugInto(_transceiver);
      }
   }

   private void connectSoundOf(PoweredAlto powered) {
      powered.connectLoudspeaker(_audioSink);
      if (_hasAudioDAC) {
         powered.connectAudioDAC(_audioSink);
      }
   }

   private void plugHyTypePrinterInto(PoweredAlto powered) {
      _hyTypePrinter.plugged();
      powered.alto().plugIntoUtilityPort(_hyTypePrinter);
   }

   private void tellThatItRuns() {
      if (!_isOff) {
         _noises.writeNoise(cycles(), HardwareNoise.RUNNING, SharedConversions.toInt(_packs.size()));
         if (_powered.alto().isPrinting()) {
            _noises.writeNoise(cycles(), HardwareNoise.PRINTING, 1);
         }
      }
   }

   private void tellThatItIsOff() {
      _noises.writeNoise(cycles(), HardwareNoise.SWITCHED_OFF, 0);
   }

   private void measureSpeed(double startMillis) {
      if (_powered.speedMeter().frameRan(_powered.alto().cycles(), startMillis, _host.nowMillis())) {
         _host.showSpeed(_powered.speedMeter().speed());
      }
   }

   private void showHaltOnce(boolean wasHalted) {
      if (!wasHalted && _powered.alto().isHalted()) {
         _host.showHalt(_powered.alto().haltReason(), _powered.alto().cycles());
      }
   }

   public InterimSession(PROMImages proms, AltoSystem system, ControlMemoryConfiguration controlMemory, int hostAddress, final AltoBoards boards,
                         InterimSessionHost host) {
      _proms              = proms;
      _system             = system;
      _controlMemory      = controlMemory;
      _hostAddress        = hostAddress;
      _boards             = boards;
      _powered            = coldAlto();
      _screen             = new PoweredScreen(_powered.screen());
      _bootKeys           = new ArrayList<>();
      _packs              = new TreeMap<>();
      _tridentPacks       = new TreeMap<>();
      _noAudioSink        = new NoAudioSink();
      _audioSink          = _noAudioSink;
      _hasAudioDAC        = false;
      _hasLoudspeaker     = false;
      _noNoises           = new NoHardwareNoiseSink();
      _noises             = _noNoises;
      _seekNoises         = new SeekNoises(_noNoises);
      _sheetNoises        = new SheetNoises(_noNoises);
      _hyTypePrinter      = null;
      _noTyping           = new HyTypeWork();
      _noCable            = new NoEthernetCable();
      _silence            = new CableActivity();
      _cable              = _noCable;
      _transceiver        = null;
      _printTray          = new PrintTray(host);
      _printedPages       = new PageQueue();
      _host               = host;
      _isOff              = false;
      _haltedAtFrameStart = false;
      _frameStartMillis   = 0;
      connect(_powered);
   }

   // public InterimSession(final InterimSession unused1) { /* no implementation */ }

   // public final InterimSession operator=(final InterimSession unused1) { /* no implementation */ }

   public void dispose() {
      if (_transceiver != null) {
         _transceiver.dispose();
      }
      if (_hyTypePrinter != null) {
         _hyTypePrinter.dispose();
      }
      if (_powered != null) {
         _powered.dispose();
      }
   }

   public final void holdBootKeys(final List<AltoKey> keys) {
      _bootKeys = new ArrayList<>(keys);
      input().holdToBoot(_bootKeys);
   }

   public final void powerOff() {
      if (_transceiver != null) {
         _transceiver.powerOff();
      }
      tellThatItIsOff();
      startCold();
      _isOff = true;
   }

   public final void powerOn() {
      _cable.receivePending();
      startCold();
      input().holdToBoot(_bootKeys);
      _isOff = false;
   }

   public final boolean isOff() {
      return _isOff;
   }

   public final AltoHardware machine() {
      return _powered.alto().machine();
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      _packs.put(unit, pack);
      _powered.loadPack(unit, pack);
   }

   public final void loadTridentPack(int drive, DiskPack pack) {
      _tridentPacks.put(drive, pack);
      _powered.loadTridentPack(drive, pack);
   }

   @Override
   public void connectAudioSink(AudioSink sink) {
      _audioSink = sink;
      connectSoundOf(_powered);
   }

   public final void connectNoises(HardwareNoiseSink noises) {
      _noises = noises;
      _seekNoises.connect(noises);
      _sheetNoises.connect(noises);
      if (_hyTypePrinter != null) {
         _hyTypePrinter.connectNoises(noises);
      }
      if (_isOff) {
         tellThatItIsOff();
      }
   }

   public final void plugAudioDAC() {
      _hasAudioDAC = true;
      _powered.connectAudioDAC(_audioSink);
   }

   public final void plugLoudspeaker() {
      _hasLoudspeaker = true;
      _powered.plugLoudspeaker();
   }

   public final void plugHyTypePrinter() {
      if (_hyTypePrinter != null) {
         _hyTypePrinter.dispose();
      }
      _hyTypePrinter = new HyTypePrinter();
      _hyTypePrinter.connect(_printedPages);
      _hyTypePrinter.connectNoises(_noises);
      plugHyTypePrinterInto(_powered);
   }

   public final void plugIntoCable(EthernetCable cable) {
      _cable = cable;
      _powered.alto().connectHostInterface(cable);
   }

   public final void missPackets() {
      _cable.dropPending();
   }

   public final void deliverPrintedPages() {
      _printedPages.deliverTo(_printTray);
   }

   public final PrintTray printTray() {
      return _printTray;
   }

   public final HyTypeWork typing() {
      return _hyTypePrinter != null ? _hyTypePrinter.work() : _noTyping;
   }

   public final CableActivity cableActivity() {
      return _transceiver != null ? _transceiver.activity() : _silence;
   }

   public final void putBackInPrintTray(final PrintedPage page) {
      _printTray.putBack(page);
   }

   public final AltoScreen screen() {
      return _screen;
   }

   @Override
   public PacedInput input() {
      return _powered.alto().input();
   }

   @Override
   public HostPointer pointer() {
      return _powered.pointer();
   }

   @Override
   public void step() {
      if (_isOff) {
         return;
      }
      startFrame(_host.nowMillis());
      _powered.alto().run(_powered.pacer().cyclesFor(_frameStartMillis));
      endFrame();
   }

   @Override
   public void plugInto(EthernetTransceiver transceiver) {
      if (_transceiver != null) {
         _transceiver.dispose();
      }
      _transceiver = new PoweredTransceiver(transceiver);
      _powered.alto().plugInto(_transceiver);
   }

   @Override
   public void startFrame(double startMillis) {
      _haltedAtFrameStart = _powered.alto().isHalted();
      _frameStartMillis   = startMillis;
      _powered.mouseFollower().step();
      _cable.receivePending();
   }

   @Override
   public void cycle() {
      _powered.alto().cycle();
   }

   @Override
   public void endFrame() {
      deliverPrintedPages();
      tellThatItRuns();
      _host.showFrame();
      measureSpeed(_frameStartMillis);
      _host.showActivity(_powered.activity(), _powered.alto().isHalted());
      _powered.activity().startFrame();
      if (_hyTypePrinter != null) {
         _hyTypePrinter.startFrame(_powered.alto().cycles());
      }
      if (_transceiver != null) {
         _transceiver.startFrame();
      }
      showHaltOnce(_haltedAtFrameStart);
   }

   @Override
   public long cycles() {
      return _powered.alto().cycles();
   }

   @Override
   public boolean isHalted() {
      return _isOff || _powered.alto().isHalted();
   }

   public final String haltReason() {
      return _powered.alto().haltReason();
   }

   public final void saveTo(SnapshotWriter writer) {
      _powered.alto().saveTo(writer);
      writer.writeBool(GlobalMembersInterimSession.OFF, _isOff);
      if (_hyTypePrinter != null) {
         writer.openSection(GlobalMembersInterimSession.HYTYPE);
         _hyTypePrinter.saveTo(writer);
         writer.closeSection();
      }
   }

   public final void restoreFrom(SnapshotReader reader) {
      _powered.alto().restoreFrom(reader);
      _isOff = reader.readBool(GlobalMembersInterimSession.OFF, false);
      if (_hyTypePrinter != null && reader.has(GlobalMembersInterimSession.HYTYPE)) {
         reader.openSection(GlobalMembersInterimSession.HYTYPE);
         _hyTypePrinter.restoreFrom(reader);
         reader.closeSection();
      }
      _powered.alto().input().pacer().releaseAll();
      _powered.activity().startFrame();
   }

}
