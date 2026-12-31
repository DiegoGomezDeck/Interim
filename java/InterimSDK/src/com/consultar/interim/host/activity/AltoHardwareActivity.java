package com.consultar.interim.host.activity;

import com.consultar.interim.activity.AudioActivity;
import com.consultar.interim.activity.CountingAudioSink;
import com.consultar.interim.activity.CountingDiskPack;
import com.consultar.interim.activity.CountingTaskSpecificFunctions;
import com.consultar.interim.activity.DiskActivity;
import com.consultar.interim.activity.TaskActivity;
import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.microcode.Tasks;
import com.consultar.interim.shared.SharedMath;
import com.consultar.interim.system.AltoHardware;
import com.consultar.interim.trident.TridentController;
import com.consultar.interim.words.Conversions;
import java.util.ArrayList;
import java.util.Objects;

public class AltoHardwareActivity {

   public static final int  TRIDENT_DRIVES = TridentController.DRIVES;
   private static final int DRIVES         = 2;
   private static final int NOVA_PC        = 6;

   private final AltoHardware                       _alto;
   private TaskActivity                             _tasks;
   private DiskActivity[]                           _disks         = new DiskActivity[2];
   private DiskActivity[]                           _tridents      = new DiskActivity[8];
   private AudioActivity                            _audio;
   private AudioActivity                            _loudspeaker;
   private ArrayList<CountingTaskSpecificFunctions> _countingFunctions;
   private ArrayList<CountingDiskPack>              _countingPacks;
   private DiabloLights[]                           _lights        = new DiabloLights[2];
   private TridentLights[]                          _tridentLights = new TridentLights[8];
   private ArrayList<CountingAudioSink>             _countingSinks;
   private long                                     _frameStartCycles;
   private int                                      _frameStartNovaPC;

   private void countEveryTaskButTheEmulator() {
      for (int number = Task.EMULATOR.getValue() + 1; number < Tasks.COUNT; number++) {
         count(Task.forValue(number));
      }
   }

   private void count(Task task) {
      _countingFunctions.add(new CountingTaskSpecificFunctions(_alto.taskSpecificFunctions(task), task, _tasks));
      _alto.connect(task, _countingFunctions.get(_countingFunctions.size() - 1));
   }

   private DiskPack counting(DiskPack pack, DiskActivity activity) {
      _countingPacks.add(new CountingDiskPack(pack, activity));
      return _countingPacks.get(_countingPacks.size() - 1);
   }

   private AudioSink counting(AudioSink sink, AudioActivity activity) {
      _countingSinks.add(new CountingAudioSink(sink, activity));
      return _countingSinks.get(_countingSinks.size() - 1);
   }

   private boolean hasBoardFor(Task task) {
      return TaskTitle.isNamed(task) && !_alto.lacksBoardOf(task);
   }

   public AltoHardwareActivity(AltoHardware alto) {
      _alto              = alto;
      _tasks             = new TaskActivity();
      _audio             = new AudioActivity();
      _loudspeaker       = new AudioActivity();
      _countingFunctions = new ArrayList<>();
      _countingPacks     = new ArrayList<>();
      _countingSinks     = new ArrayList<>();
      _frameStartCycles  = 0;
      _frameStartNovaPC  = 0;
      for (int drive = 0; drive < AltoHardwareActivity.DRIVES; drive++) {
         _disks[drive]  = new DiskActivity();
         _lights[drive] = new DiabloLights(_disks[drive], _tasks);
      }
      for (int drive = 0; drive < AltoHardwareActivity.TRIDENT_DRIVES; drive++) {
         _tridents[drive]      = new DiskActivity();
         _tridentLights[drive] = new TridentLights(_tridents[drive]);
      }
      countEveryTaskButTheEmulator();
      startFrame();
   }

   public void dispose() {
      for (CountingTaskSpecificFunctions functions : _countingFunctions) {
         if (functions != null) {
            functions.dispose();
         }
      }
      for (CountingDiskPack pack : _countingPacks) {
         if (pack != null) {
            pack.dispose();
         }
      }
      for (CountingAudioSink sink : _countingSinks) {
         if (sink != null) {
            sink.dispose();
         }
      }
      for (DiabloLights lights : _lights) {
         if (lights != null) {
            lights.dispose();
         }
      }
      for (TridentLights lights : _tridentLights) {
         if (lights != null) {
            lights.dispose();
         }
      }
      for (DiskActivity disk : _disks) {
         if (disk != null) {
            disk.dispose();
         }
      }
      for (DiskActivity trident : _tridents) {
         if (trident != null) {
            trident.dispose();
         }
      }
   }

   // public AltoHardwareActivity(final AltoHardwareActivity unused1) { /* no implementation */ }

   // public final AltoHardwareActivity operator=(final AltoHardwareActivity unused1) { /* no implementation */ }

   public final DiskPack counting(DiskUnit unit, DiskPack pack) {
      final int drive = unit.getValue();
      _lights[drive].load();
      return counting(pack, _disks[drive]);
   }

   public final DiskPack countingTrident(int drive, DiskPack pack) {
      _tridentLights[drive].load();
      return counting(pack, _tridents[drive]);
   }

   public final AudioSink counting(AudioSink sink) {
      return counting(sink, _audio);
   }

   public final AudioSink countingLoudspeaker(AudioSink sink) {
      return counting(sink, _loudspeaker);
   }

   public final int frameCycles() {
      return Conversions.lowIntOf(_alto.clock().cycles() - _frameStartCycles);
   }

   public final int taskCycles(Task task) {
      if (task == Task.EMULATOR) {
         return frameCycles() - _tasks.countedCycles();
      }
      return _tasks.cycles(task);
   }

   public final int groupCycles(final String group) {
      int cycles = 0;
      for (int number = 0; number < Tasks.COUNT; number++) {
         final Task task = Task.forValue(number);
         cycles += Objects.equals(TaskGroup.of(task), group) ? taskCycles(task) : 0;
      }
      return cycles;
   }

   public final int groupPercent(final String group) {
      return frameCycles() == 0 ? 0 : SharedMath.roundToInt(100.0 * groupCycles(group) / frameCycles());
   }

   public final boolean isShown(Task task) {
      return hasBoardFor(task) || taskCycles(task) > 0;
   }

   public final int emulatorMPC() {
      return _alto.processor().mpc(Task.EMULATOR);
   }

   public final int novaPC() {
      return _alto.processor().registers().r(AltoHardwareActivity.NOVA_PC) & 0xFFFF;
   }

   public final boolean isNovaPCMoving() {
      return novaPC() != _frameStartNovaPC;
   }

   public final DiabloLights lights(DiskUnit unit) {
      return _lights[unit.getValue()];
   }

   public final TridentLights tridentLights(int drive) {
      return _tridentLights[drive];
   }

   public final int dacSamples() {
      return _audio.samples();
   }

   public final int dacSwing() {
      return _audio.swing();
   }

   public final boolean isLoudspeakerSounding() {
      return _loudspeaker.samples() > 0;
   }

   public final void startFrame() {
      _tasks.clear();
      for (final DiskActivity disk : _disks) {
         disk.clear();
      }
      for (final DiskActivity trident : _tridents) {
         trident.clear();
      }
      _audio.clear();
      _loudspeaker.clear();
      _frameStartCycles = _alto.clock().cycles();
      _frameStartNovaPC = novaPC();
   }

}
