package com.consultar.interim.host.room;

import com.consultar.interim.host.activity.AltoHardwareActivity;
import com.consultar.interim.host.activity.CableActivity;

public class HeldLights {

   private static final int FLASH_CYCLES = 900000;
   private static final int SOUND_CYCLES = 1500000;
   private static final int SHEET_CYCLES = 6500000;

   private AltoLights _lights;
   private int[]      _cyclesLeft = new int[15];
   private boolean    _hasPrinted;
   private boolean    _hasTyped;
   private DeviceWork _cable;

   private static int cyclesHeld(int light, DeviceWork work) {
      if (light == AltoLights.DOVER) {
         return HeldLights.SHEET_CYCLES;
      }
      return AltoLights.isSound(light) || light == AltoLights.HYTYPE || work == DeviceWork.COLLIDING ? HeldLights.SOUND_CYCLES
            : HeldLights.FLASH_CYCLES;
   }

   private boolean stays(int light, DeviceWork work) {
      return work == DeviceWork.IDLE || (_lights.work(light) == DeviceWork.COLLIDING && work != DeviceWork.COLLIDING);
   }

   private static DeviceWork workOf(boolean hasWritten) {
      return hasWritten ? DeviceWork.GIVING_OUT : DeviceWork.IDLE;
   }

   private boolean changes(int light, DeviceWork work, int cycles) {
      if (stays(light, work) && _cyclesLeft[light] > cycles) {
         _cyclesLeft[light] -= cycles;
         return false;
      }
      _cyclesLeft[light] = work == DeviceWork.IDLE ? 0 : HeldLights.cyclesHeld(light, work);
      return _lights.changeTo(light, work);
   }

   public HeldLights() {
      _lights     = new AltoLights();
      _hasPrinted = false;
      _hasTyped   = false;
      _cable      = DeviceWork.IDLE;
      for (int light = 0; light < AltoLights.COUNT; light++) {
         _cyclesLeft[light] = 0;
      }
   }

   public final void printed() {
      _hasPrinted = true;
   }

   public final void typed() {
      _hasTyped = true;
   }

   public final void communicated(final CableActivity cable) {
      _cable = AltoLights.workOf(cable);
   }

   public final boolean ran(final AltoHardwareActivity activity) {
      return ran(AltoLights.of(activity), activity.frameCycles());
   }

   public final boolean ran(final AltoLights now, int cycles) {
      boolean changed = false;
      for (int light = 0; light < AltoLights.DOVER; light++) {
         if (changes(light, now.work(light), cycles)) {
            changed = true;
         }
      }
      if (changes(AltoLights.DOVER, HeldLights.workOf(_hasPrinted), cycles)) {
         changed = true;
      }
      if (changes(AltoLights.HYTYPE, HeldLights.workOf(_hasTyped), cycles)) {
         changed = true;
      }
      if (changes(AltoLights.TRANSCEIVER, _cable, cycles)) {
         changed = true;
      }
      _hasPrinted = false;
      _hasTyped   = false;
      _cable      = DeviceWork.IDLE;
      if (now.work(AltoLights.AUDIO_DAC) != DeviceWork.IDLE && _lights.changeVolumeTo(now.volume())) {
         changed = true;
      }
      return changed;
   }

   public final void turnOff() {
      _hasPrinted = false;
      _hasTyped   = false;
      _cable      = DeviceWork.IDLE;
      for (int light = 0; light < AltoLights.COUNT; light++) {
         _lights.show(light, DeviceWork.IDLE);
         _cyclesLeft[light] = 0;
      }
      _lights.changeVolumeTo(new AltoLights().volume());
   }

   public final AltoLights lights() {
      return _lights;
   }

   public void dispose() {
   }

}
