package com.consultar.interim.host.room;

import com.consultar.interim.host.activity.AltoHardwareActivity;

public class HeldLights {

   private static final int FLASH_CYCLES = 300000;
   private static final int SOUND_CYCLES = 1500000;
   private static final int SHEET_CYCLES = 6500000;

   private AltoLights _lights;
   private int[]      _cyclesLeft = new int[13];
   private boolean    _hasPrinted;

   private static int cyclesHeld(int light) {
      if (light == AltoLights.DOVER) {
         return HeldLights.SHEET_CYCLES;
      }
      return AltoLights.isSound(light) ? HeldLights.SOUND_CYCLES : HeldLights.FLASH_CYCLES;
   }

   private boolean changes(int light, DeviceWork work, int cycles) {
      if (work != DeviceWork.IDLE) {
         _cyclesLeft[light] = HeldLights.cyclesHeld(light);
         return _lights.changeTo(light, work);
      }
      if (_cyclesLeft[light] > cycles) {
         _cyclesLeft[light] -= cycles;
         return false;
      }
      _cyclesLeft[light] = 0;
      return _lights.changeTo(light, DeviceWork.IDLE);
   }

   public HeldLights() {
      _lights     = new AltoLights();
      _hasPrinted = false;
      for (int light = 0; light < AltoLights.COUNT; light++) {
         _cyclesLeft[light] = 0;
      }
   }

   public final void printed() {
      _hasPrinted = true;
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
      if (changes(AltoLights.DOVER, _hasPrinted ? DeviceWork.GIVING_OUT : DeviceWork.IDLE, cycles)) {
         changed = true;
      }
      _hasPrinted = false;
      if (now.work(AltoLights.AUDIO_DAC) != DeviceWork.IDLE && _lights.changeVolumeTo(now.volume())) {
         changed = true;
      }
      return changed;
   }

   public final void turnOff() {
      _hasPrinted = false;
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
