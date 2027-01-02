package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.disk.DiabloModel;
import com.consultar.interim.host.audio.SoundSource;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.timing.AltoTiming;
import java.util.ArrayList;
import java.util.Arrays;

public class AltoHardwareSound implements SoundSource, HardwareNoiseSink {

   public static final double  VOLUME              = 10;
   public static final double  BACKGROUND          = -6;
   private static final double STRIKE_VOLUME       = -4;
   private static final double STRIKE_SECONDS      = 0.016;
   private static final double STRIKE_RING_SECONDS = 0.011;
   private static final double LOAD_VOLUME         = 5;
   private static final double LOAD_RING_SECONDS   = 0.035;
   private static final double KNOCK_VOLUME        = 0;
   private static final double KNOCK_RING_SECONDS  = 0.045;
   private static final double KNOCK_SECONDS       = 0.09;
   private static final double STOPPED_SECONDS     = 0.25;
   private static final double PRESENCE_SECONDS    = 0.05;
   private static final double BACKGROUND_SECONDS  = 0.1;

   private final int     _framesPerSecond;
   private NoiseSchedule _schedule;
   private FanSound      _fans;
   private DiskSound     _disk;
   private DoverSound    _dover;
   private NoiseBursts   _seeks;
   private NoiseBursts   _headLoads;
   private NoiseBursts   _strikes;
   private NoiseBursts   _knocks;
   private boolean       _isPowered;
   private boolean       _wasEverHeard;
   private int           _disks;
   private double        _disksLoudness;
   private long          _lastRunningFrame;
   private long          _lastPrintingFrame;
   private long          _nextStrikeFrame;
   private boolean       _hearsFansAndMotors;
   private Fade          _presence;
   private Fade          _fansLoudness;
   private Fade          _motorsLoudness;

   private long framesIn(double seconds) {
      return SharedConversions.truncated(seconds * _framesPerSecond);
   }

   private void forgetWhatNobodyHeard(long cycle) {
      if (_schedule.isTooFarAhead(cycle)) {
         _seeks.forgetAll();
         _strikes.forgetAll();
         _knocks.forgetAll();
         _nextStrikeFrame = _schedule.frame();
      }
   }

   private void running(int disks) {
      if (!_wasEverHeard) {
         _fans.startAtFullSpeed();
         if (disks > 0) {
            _disk.startAtFullSpeed();
         }
      }
      if (disks > 0) {
         _disksLoudness = Math.sqrt((double) disks);
      }
      _wasEverHeard     = true;
      _isPowered        = true;
      _disks            = disks;
      _lastRunningFrame = _schedule.frame();
   }

   private void switchOff() {
      _wasEverHeard = true;
      _isPowered    = false;
      _disks        = 0;
   }

   private void seek(long frame, final DiabloModel model, int tracks) {
      if (tracks > 0) {
         final double travelSeconds = SharedConversions.toDouble(model.seekNanoseconds(tracks))
               / SharedConversions.toDouble(AltoTiming.NANOSECONDS_PER_SECOND);
         _seeks.add(new SeekBurst(tracks, travelSeconds, frame, _framesPerSecond));
      }
   }

   private void strike(long frame) {
      if (frame >= _nextStrikeFrame) {
         _strikes.add(new StrikeBurst(AltoHardwareSound.STRIKE_VOLUME, AltoHardwareSound.STRIKE_RING_SECONDS, frame, _framesPerSecond));
         _nextStrikeFrame = frame + framesIn(AltoHardwareSound.STRIKE_SECONDS);
      }
   }

   private void feedSheet(long frame) {
      _knocks.add(new StrikeBurst(AltoHardwareSound.KNOCK_VOLUME, AltoHardwareSound.KNOCK_RING_SECONDS, frame, _framesPerSecond));
      _knocks.add(new StrikeBurst(AltoHardwareSound.KNOCK_VOLUME, AltoHardwareSound.KNOCK_RING_SECONDS,
            frame + framesIn(AltoHardwareSound.KNOCK_SECONDS), _framesPerSecond));
   }

   private void loadHeads() {
      final long frame = _schedule.frame();
      _headLoads.add(new StrikeBurst(AltoHardwareSound.LOAD_VOLUME - 4, AltoHardwareSound.LOAD_RING_SECONDS, frame, _framesPerSecond));
      _headLoads.add(new StrikeBurst(AltoHardwareSound.LOAD_VOLUME, AltoHardwareSound.LOAD_RING_SECONDS, frame + framesIn(0.09), _framesPerSecond));
      _headLoads
            .add(new StrikeBurst(AltoHardwareSound.LOAD_VOLUME - 6, AltoHardwareSound.LOAD_RING_SECONDS, frame + framesIn(0.342), _framesPerSecond));
   }

   private boolean isPresent() {
      return !_isPowered || _schedule.frame() - _lastRunningFrame < framesIn(AltoHardwareSound.STOPPED_SECONDS);
   }

   private boolean isPrinting() {
      return _schedule.frame() - _lastPrintingFrame < framesIn(AltoHardwareSound.STOPPED_SECONDS);
   }

   private boolean areMotorsHeard() {
      final boolean justSpins = _disks > 0 && _disk.isAtFullSpeed();
      return _hearsFansAndMotors || !justSpins;
   }

   private double nextOfFansAndDover() {
      double level = 0;
      if (_isPowered || !_fans.isStill()) {
         level += _fans.next(_isPowered);
      }
      if (isPrinting() || !_dover.isStill()) {
         level += _dover.next(isPrinting());
      }
      return level * _fansLoudness.next(_hearsFansAndMotors);
   }

   private double nextOfDisk() {
      final boolean wasAtFullSpeed = _disk.isAtFullSpeed();
      final double  level          = _disk.next(_disks > 0) * _disksLoudness * _motorsLoudness.next(areMotorsHeard());
      if (!wasAtFullSpeed && _disk.isAtFullSpeed()) {
         loadHeads();
      }
      return level;
   }

   public AltoHardwareSound(HardwareWaveforms waveforms, final AltoVoice voice, int framesPerSecond) {
      _framesPerSecond    = framesPerSecond;
      _schedule           = new NoiseSchedule(framesPerSecond);
      _fans               = new FanSound(waveforms.fans(), voice, framesPerSecond);
      _disk               = new DiskSound(waveforms.disk(), voice, framesPerSecond);
      _dover              = new DoverSound(voice, framesPerSecond);
      _seeks              = new NoiseBursts(new ArrayList<>(Arrays.asList(-46.0, -35.0, -33.0, -33.0, -36.0, -41.0, -50.0)), 2, framesPerSecond);
      _headLoads          = new NoiseBursts(new ArrayList<>(Arrays.asList(-46.0, -34.0, -30.0, -33.0, -28.0, -25.0, -29.0)), 3, framesPerSecond);
      _strikes            = new NoiseBursts(new ArrayList<>(Arrays.asList(-33.0, -28.0, -23.0, -24.0, -25.0, -31.0, -45.0)), 2000, framesPerSecond);
      _knocks             = new NoiseBursts(new ArrayList<>(Arrays.asList(-35.0, -28.5, -26.5, -30.5, -28.0, -40.0, -62.0)), 4000, framesPerSecond);
      _isPowered          = false;
      _wasEverHeard       = false;
      _disks              = 0;
      _disksLoudness      = 1;
      _lastRunningFrame   = 0;
      _lastPrintingFrame  = -framesPerSecond;
      _nextStrikeFrame    = 0;
      _hearsFansAndMotors = true;
      _presence           = new Fade(0, AltoHardwareSound.PRESENCE_SECONDS, framesPerSecond);
      _fansLoudness       = new Fade(1, AltoHardwareSound.BACKGROUND_SECONDS, framesPerSecond);
      _motorsLoudness     = new Fade(1, AltoHardwareSound.BACKGROUND_SECONDS, framesPerSecond);
   }

   // public AltoHardwareSound(final AltoHardwareSound unused1) { /* no implementation */ }

   // public final AltoHardwareSound operator=(final AltoHardwareSound unused1) { /* no implementation */ }

   @Override
   public void writeNoise(long cycle, HardwareNoise noise, int size) {
      forgetWhatNobodyHeard(cycle);
      final long frame = _schedule.frameOf(cycle);
      switch (noise) {
      case RUNNING:
         running(size);
         break;
      case SWITCHED_OFF:
         switchOff();
         break;
      case SEEK:
         seek(frame, DiabloModel.MODEL_31, size);
         break;
      case DIABLO_44_SEEK:
         seek(frame, DiabloModel.MODEL_44, size);
         break;
      case STRIKE:
         strike(frame);
         break;
      case PRINTING:
         _lastPrintingFrame = _schedule.frame();
         break;
      case SHEET:
         feedSheet(frame);
         break;
      }
   }

   public final void hearFansAndMotors(boolean areHeard) {
      _hearsFansAndMotors = areHeard;
   }

   @Override
   public float nextLevel() {
      _schedule.advance();
      final double presence = _presence.next(isPresent());
      if (presence < GlobalMembersAltoHardwareSound.SILENCE) {
         return 0;
      }
      double background = nextOfFansAndDover();
      if (_disks > 0 || !_disk.isStill()) {
         background += nextOfDisk();
      }
      final long   frame = _schedule.frame();
      final double level = _seeks.next(frame) + _headLoads.next(frame) + _strikes.next(frame) + _knocks.next(frame)
            + background * SoundMath.decibels(AltoHardwareSound.BACKGROUND);
      return SharedConversions.toFloat(level * presence * SoundMath.decibels(AltoHardwareSound.VOLUME));
   }

   public void dispose() {
   }

}
