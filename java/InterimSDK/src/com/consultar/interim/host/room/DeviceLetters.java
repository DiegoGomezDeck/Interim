package com.consultar.interim.host.room;

import com.consultar.interim.shared.SharedConversions;

public class DeviceLetters {

   private static final double SMALLEST          = 8;
   private static final double WIDTH_OF_A_LETTER = 0.56;
   private static final double SIDES_OF_A_NAME   = 10;

   private double _size;

   public DeviceLetters(double size) {
      _size = size;
   }

   public static DeviceLetters fitting(final String name, double width, double largest) {
      final double fitting = (width - DeviceLetters.SIDES_OF_A_NAME) / (SharedConversions.toInt(name.length()) * DeviceLetters.WIDTH_OF_A_LETTER);
      return new DeviceLetters(Math.max(DeviceLetters.SMALLEST, Math.min(largest, fitting)));
   }

   public final double size() {
      return _size;
   }

   public final double widthOf(final String name) {
      return SharedConversions.toInt(name.length()) * _size * DeviceLetters.WIDTH_OF_A_LETTER + DeviceLetters.SIDES_OF_A_NAME;
   }

   public final double height() {
      return DrawnDevice.nameHeightFor(_size);
   }

   public void dispose() {
   }

}
