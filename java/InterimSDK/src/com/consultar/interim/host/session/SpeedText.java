package com.consultar.interim.host.session;

import com.consultar.interim.shared.SharedMath;

public class SpeedText {

   private static String withOneDecimal(double value) {
      final int tenths = SharedMath.roundToInt(value * 10);
      return String.valueOf(tenths / 10) + "." + String.valueOf(tenths % 10);
   }

   private static String withTwoDecimals(double value) {
      final int hundredths = SharedMath.roundToInt(value * 100);
      return String.valueOf(hundredths / 100) + "." + String.valueOf(hundredths / 10 % 10) + String.valueOf(hundredths % 10);
   }

   public static String of(final Speed speed) {
      return SpeedText.withOneDecimal(speed.cyclesPerSecond() / GlobalMembersSpeedText.MILLION) + " Mcycles/s \u00b7 " + SpeedText.ratio(speed)
            + " real time";
   }

   public static String ratio(final Speed speed) {
      return SpeedText.withTwoDecimals(speed.realTimeRatio()) + "\u00d7";
   }

   public static String withFrameTime(final Speed speed) {
      return SpeedText.of(speed) + " \u00b7 " + SpeedText.withOneDecimal(speed.millisPerFrame()) + " ms/frame";
   }

   public void dispose() {
   }

}
