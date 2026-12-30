package com.consultar.interim.host.panels;

public class RoomButton {

   public static final double NOTICE_SECONDS = 2;
   public static final double HOLD_SECONDS   = 2;
   public static final double STILL          = 10;

   public static String name() {
      return GlobalMembersRoomButton.NAME;
   }

   public static String detail() {
      return GlobalMembersRoomButton.DETAIL;
   }

   public static String howToBringBack() {
      return GlobalMembersRoomButton.HOW_TO_BRING_BACK;
   }

   public static boolean isStill(final PagePoint start, final PagePoint now) {
      return Math.hypot(now.x() - start.x(), now.y() - start.y()) <= RoomButton.STILL;
   }

   public void dispose() {
   }

}
