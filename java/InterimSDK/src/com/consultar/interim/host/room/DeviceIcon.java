package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class DeviceIcon {

   private static List<List<PagePoint>> audioDAC() {
      return DeviceIcon.withSoundWaves(new ArrayList<>(
            Arrays.asList(new ArrayList<>(Arrays.asList(new PagePoint(2, 17), new PagePoint(4.5, 17), new PagePoint(4.5, 12), new PagePoint(7.2, 12),
                                                        new PagePoint(7.2, 6), new PagePoint(10.5, 6), new PagePoint(10.5, 11),
                                                        new PagePoint(12.8, 11), new PagePoint(12.8, 17), new PagePoint(15, 17))))));
   }

   private static List<List<PagePoint>> loudspeaker() {
      return DeviceIcon
            .withSoundWaves(new ArrayList<>(Arrays.asList(DeviceIcon.box(3, 3, 14.5, 21), DeviceIcon.oval(new PagePoint(8.75, 14.5), 3.6, 3.6),
                                                          DeviceIcon.oval(new PagePoint(8.75, 6.8), 1.4, 1.4))));
   }

   private static List<List<PagePoint>> dover() {
      return new ArrayList<>(
            Arrays.asList(DeviceIcon.box(2.5, 10, 21.5, 21), new ArrayList<>(Arrays.asList(new PagePoint(2.5, 14), new PagePoint(21.5, 14))),
                          new ArrayList<>(Arrays.asList(new PagePoint(6, 17.5), new PagePoint(11, 17.5))),
                          new ArrayList<>(
                                Arrays.asList(new PagePoint(12.5, 10), new PagePoint(12.5, 3), new PagePoint(19, 3), new PagePoint(19, 10))),
                          new ArrayList<>(Arrays.asList(new PagePoint(14.5, 5.8), new PagePoint(17, 5.8)))));
   }

   private static List<List<PagePoint>> hyType() {
      return new ArrayList<>(
            Arrays.asList(new ArrayList<>(Arrays.asList(new PagePoint(7, 11), new PagePoint(7, 3), new PagePoint(17, 3), new PagePoint(17, 11))),
                          new ArrayList<>(Arrays.asList(new PagePoint(9.5, 5.5), new PagePoint(14.5, 5.5))),
                          new ArrayList<>(Arrays.asList(new PagePoint(9.5, 8), new PagePoint(14.5, 8))),
                          new ArrayList<>(Arrays.asList(new PagePoint(1.5, 11), new PagePoint(22.5, 11))),
                          new ArrayList<>(
                                Arrays.asList(new PagePoint(4, 11), new PagePoint(2.5, 20), new PagePoint(21.5, 20), new PagePoint(20, 11))),
                          DeviceIcon.oval(new PagePoint(12, 15.5), 1.8, 1.8)));
   }

   private static List<List<PagePoint>> diablo() {
      return new ArrayList<>(
            Arrays.asList(DeviceIcon.box(2.5, 11, 21.5, 20),
                          new ArrayList<>(Arrays.asList(new PagePoint(5, 11), new PagePoint(5, 8), new PagePoint(19, 8), new PagePoint(19, 11))),
                          DeviceIcon.arc(new PagePoint(12, 8), 3, 3.5, 180, 360),
                          new ArrayList<>(Arrays.asList(new PagePoint(5.5, 15.5), new PagePoint(13, 15.5))),
                          new ArrayList<>(Arrays.asList(new PagePoint(17, 15.5), new PagePoint(18.5, 15.5)))));
   }

   private static List<List<PagePoint>> trident() {
      return new ArrayList<>(
            Arrays.asList(new ArrayList<>(Arrays.asList(new PagePoint(5, 6), new PagePoint(5, 21), new PagePoint(19, 21), new PagePoint(19, 6))),
                          DeviceIcon.oval(new PagePoint(12, 6), 7, 3), DeviceIcon.oval(new PagePoint(12, 6), 2, 0.8),
                          new ArrayList<>(Arrays.asList(new PagePoint(8, 17), new PagePoint(16, 17)))));
   }

   private static List<List<PagePoint>> withSoundWaves(List<List<PagePoint>> lines) {
      lines.add(DeviceIcon.arc(new PagePoint(15.5, 12), 3.6, 3.6, -50, 50));
      lines.add(DeviceIcon.arc(new PagePoint(15.5, 12), 7, 7, -50, 50));
      return lines;
   }

   private static List<PagePoint> box(double left, double top, double right, double bottom) {
      return new ArrayList<>(Arrays.asList(new PagePoint(left, top), new PagePoint(right, top), new PagePoint(right, bottom),
                                           new PagePoint(left, bottom), new PagePoint(left, top)));
   }

   private static List<PagePoint> arc(final PagePoint centre, double across, double down, double fromDegrees, double toDegrees) {
      final int            steps = SharedConversions.truncated(Math.ceil((toDegrees - fromDegrees) / GlobalMembersDeviceIcon.STEP_DEGREES));
      ArrayList<PagePoint> line  = new ArrayList<>();
      for (int step = 0; step <= steps; step++) {
         final double angle = (fromDegrees + step * (toDegrees - fromDegrees) / steps) * GlobalMembersDeviceIcon.RADIANS;
         line.add(new PagePoint(centre.x() + across * Math.cos(angle), centre.y() + down * Math.sin(angle)));
      }
      return line;
   }

   private static List<PagePoint> oval(final PagePoint centre, double across, double down) {
      return DeviceIcon.arc(centre, across, down, 0, 360);
   }

   public static final double SIDE = 24;

   public static List<List<PagePoint>> of(DeviceKind kind) {
      switch (kind) {
      case AUDIO_DAC:
         return DeviceIcon.audioDAC();
      case LOUDSPEAKER:
         return DeviceIcon.loudspeaker();
      case DOVER:
         return DeviceIcon.dover();
      case HYTYPE:
         return DeviceIcon.hyType();
      case SECOND_DIABLO:
         return DeviceIcon.diablo();
      case TRIDENT_T80:
      case TRIDENT_T300:
         return DeviceIcon.trident();
      }
      return new ArrayList<>();
   }

   public void dispose() {
   }

}
