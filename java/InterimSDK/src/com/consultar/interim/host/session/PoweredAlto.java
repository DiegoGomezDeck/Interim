package com.consultar.interim.host.session;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.cpu.ControlMemoryConfiguration;
import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.host.activity.AltoHardwareActivity;
import com.consultar.interim.host.audio.Loudspeaker;
import com.consultar.interim.host.input.HostPointer;
import com.consultar.interim.host.input.MouseFollower;
import com.consultar.interim.host.input.MouseLocation;
import com.consultar.interim.host.screen.FrameBufferScreen;
import com.consultar.interim.system.Alto;
import com.consultar.interim.system.AltoBoards;
import com.consultar.interim.system.AltoSystem;

public class PoweredAlto {

   private Alto                    _alto;
   private final MouseLocation     _mouseLocation;
   private final FrameBufferScreen _screen;
   private AltoHardwareActivity    _activity;
   private Loudspeaker             _loudspeaker;
   private RealTimePacer           _pacer;
   private MouseFollower           _mouseFollower;
   private HostPointer             _pointer;
   private SpeedMeter              _speedMeter;

   public PoweredAlto(PROMImages proms, AltoSystem system, ControlMemoryConfiguration controlMemory, int hostAddress, final AltoBoards boards) {
      _alto          = new Alto(proms, system, controlMemory, hostAddress, boards);
      _mouseLocation = new MouseLocation(_alto.mainMemory());
      _screen        = new FrameBufferScreen(_alto.frameBuffer());
      _activity      = new AltoHardwareActivity(_alto.machine());
      _loudspeaker   = new Loudspeaker();
      _pacer         = new RealTimePacer();
      _mouseFollower = new MouseFollower(_mouseLocation, _alto.input());
      _pointer       = new HostPointer(_mouseLocation, _mouseFollower, _screen.width(), _screen.height());
      _speedMeter    = new SpeedMeter(GlobalMembersPoweredAlto.ONE_SECOND_MILLIS);
   }

   // public PoweredAlto(final PoweredAlto unused1) { /* no implementation */ }

   // public final PoweredAlto operator=(final PoweredAlto unused1) { /* no implementation */ }

   public final Alto alto() {
      return _alto;
   }

   public final FrameBufferScreen screen() {
      return _screen;
   }

   public final AltoHardwareActivity activity() {
      return _activity;
   }

   public final RealTimePacer pacer() {
      return _pacer;
   }

   public final MouseFollower mouseFollower() {
      return _mouseFollower;
   }

   public final HostPointer pointer() {
      return _pointer;
   }

   public final SpeedMeter speedMeter() {
      return _speedMeter;
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      _alto.loadPack(unit, _activity.counting(unit, pack));
   }

   public final void loadTridentPack(int drive, DiskPack pack) {
      _alto.loadTridentPack(drive, _activity.countingTrident(drive, pack));
   }

   public final void connectAudioDAC(AudioSink sink) {
      _alto.connectAudioSink(_activity.counting(sink));
   }

   public final void connectLoudspeaker(AudioSink sink) {
      _loudspeaker.connect(_activity.countingLoudspeaker(sink));
   }

   public final void plugLoudspeaker() {
      _alto.plugIntoUtilityPort(_loudspeaker);
   }

   public void dispose() {
   }

}
