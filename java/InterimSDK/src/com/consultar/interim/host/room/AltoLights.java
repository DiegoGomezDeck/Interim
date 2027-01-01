package com.consultar.interim.host.room;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.host.activity.AltoHardwareActivity;
import com.consultar.interim.host.activity.CableActivity;

public class AltoLights {

   public static final int     NONE          = -1;
   public static final int     FIRST_DIABLO  = 0;
   public static final int     SECOND_DIABLO = 1;
   public static final int     AUDIO_DAC     = 2;
   public static final int     LOUDSPEAKER   = 3;
   public static final int     FIRST_TRIDENT = 4;
   public static final int     DOVER         = AltoLights.FIRST_TRIDENT + AltoHardwareActivity.TRIDENT_DRIVES;
   public static final int     HYTYPE        = AltoLights.DOVER + 1;
   public static final int     TRANSCEIVER   = AltoLights.HYTYPE + 1;
   public static final int     COUNT         = AltoLights.TRANSCEIVER + 1;
   private static final int    SOFT          = 010000;
   private static final int    LOUD          = 040000;
   private static final double DIM           = 0.6;
   private static final double HALF          = 0.8;
   private static final double WHOLE         = 1;

   private DeviceWork[] _works = new DeviceWork[15];
   private double       _volume;

   private static DeviceWork workOf(boolean isReading, boolean isWriting) {
      if (isWriting) {
         return DeviceWork.GIVING_OUT;
      }
      return isReading ? DeviceWork.TAKING_IN : DeviceWork.IDLE;
   }

   private static double volumeOf(int swing) {
      if (swing == 0 || swing >= AltoLights.LOUD) {
         return AltoLights.WHOLE;
      }
      return swing >= AltoLights.SOFT ? AltoLights.HALF : AltoLights.DIM;
   }

   public AltoLights() {
      _volume = AltoLights.WHOLE;
      for (int light = 0; light < AltoLights.COUNT; light++) {
         _works[light] = DeviceWork.IDLE;
      }
   }

   public static DeviceWork workOf(final CableActivity cable) {
      return cable.hasCollided() ? DeviceWork.COLLIDING : AltoLights.workOf(cable.isReceiving(), cable.isSending());
   }

   public static AltoLights of(final AltoHardwareActivity activity) {
      AltoLights lights = new AltoLights();
      lights.show(AltoLights.FIRST_DIABLO, AltoLights.workOf(activity.lights(DiskUnit.DP0).isReading(), activity.lights(DiskUnit.DP0).isWriting()));
      lights.show(AltoLights.SECOND_DIABLO, AltoLights.workOf(activity.lights(DiskUnit.DP1).isReading(), activity.lights(DiskUnit.DP1).isWriting()));
      lights.show(AltoLights.AUDIO_DAC, AltoLights.workOf(activity.dacSwing() > 0, false));
      lights.show(AltoLights.LOUDSPEAKER, AltoLights.workOf(activity.isLoudspeakerSounding(), false));
      for (int drive = 0; drive < AltoHardwareActivity.TRIDENT_DRIVES; drive++) {
         lights.show(AltoLights.FIRST_TRIDENT + drive,
                     AltoLights.workOf(activity.tridentLights(drive).isReading(), activity.tridentLights(drive).isWriting()));
      }
      lights.showVolume(AltoLights.volumeOf(activity.dacSwing()));
      return lights;
   }

   public static int indexOf(final AltoDevice device) {
      switch (device.kind()) {
      case AUDIO_DAC:
         return AltoLights.AUDIO_DAC;
      case LOUDSPEAKER:
         return AltoLights.LOUDSPEAKER;
      case FIRST_DIABLO:
         return AltoLights.FIRST_DIABLO;
      case SECOND_DIABLO:
         return AltoLights.SECOND_DIABLO;
      case TRIDENT_T80:
      case TRIDENT_T300:
         return AltoLights.FIRST_TRIDENT + device.drive();
      case DOVER:
         return AltoLights.DOVER;
      case HYTYPE:
         return AltoLights.HYTYPE;
      }
      return AltoLights.NONE;
   }

   public static boolean isSound(int light) {
      return light == AltoLights.AUDIO_DAC || light == AltoLights.LOUDSPEAKER;
   }

   public final void show(int light, DeviceWork work) {
      _works[light] = work;
   }

   public final void showVolume(double volume) {
      _volume = volume;
   }

   public final DeviceWork work(int light) {
      return _works[light];
   }

   public final double volume() {
      return _volume;
   }

   public final double brightness(int light) {
      return light == AltoLights.AUDIO_DAC ? _volume : AltoLights.WHOLE;
   }

   public final int color(int light) {
      switch (_works[light]) {
      case IDLE:
         return DrawingColors.LIGHT;
      case TAKING_IN:
         return DrawingColors.INCOMING;
      case GIVING_OUT:
         return DrawingColors.OUTGOING;
      case COLLIDING:
         return DrawingColors.CLASHING;
      }
      return DrawingColors.LIGHT;
   }

   public final boolean changeTo(int light, DeviceWork work) {
      if (_works[light] == work) {
         return false;
      }
      _works[light] = work;
      return true;
   }

   public final boolean changeVolumeTo(double volume) {
      if (_volume == volume) {
         return false;
      }
      _volume = volume;
      return true;
   }

   public void dispose() {
   }

}
