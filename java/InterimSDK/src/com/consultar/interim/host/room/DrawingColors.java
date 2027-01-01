package com.consultar.interim.host.room;

public class DrawingColors {

   public static final int INK      = 0x121417;
   public static final int WHITE    = 0xffffff;
   public static final int CREAM    = 0xefe6cf;
   public static final int SHADE    = 0xd9ceb1;
   public static final int CHARCOAL = 0x2b2d31;
   public static final int KEY      = 0xfbf9f2;
   public static final int PACK     = 0xe9e9e6;
   public static final int GREY     = 0x8b9095;
   public static final int METAL    = 0xb3b7bb;
   public static final int RIM      = 0x8d8a83;
   public static final int PLATE    = 0x6d6a66;
   public static final int LINE     = 0x5a6069;
   public static final int BLUE     = 0x4a6fb8;
   public static final int YELLOW   = 0xe8c53a;
   public static final int ORANGE   = 0xe58a2e;
   public static final int GREEN    = 0x6fd36a;
   public static final int RED      = 0xd8573c;
   public static final int LIGHT    = 0x50555d;
   public static final int INCOMING = 0x8ab4ff;
   public static final int OUTGOING = 0xffb020;
   public static final int CLASHING = 0xff5a4d;

   public static int unlit(int color) {
      final int red   = color / (GlobalMembersDrawingColors.CHANNEL * GlobalMembersDrawingColors.CHANNEL) * GlobalMembersDrawingColors.UNLIT
            / GlobalMembersDrawingColors.WHOLE;
      final int green = color / GlobalMembersDrawingColors.CHANNEL % GlobalMembersDrawingColors.CHANNEL * GlobalMembersDrawingColors.UNLIT
            / GlobalMembersDrawingColors.WHOLE;
      final int blue  = color % GlobalMembersDrawingColors.CHANNEL * GlobalMembersDrawingColors.UNLIT / GlobalMembersDrawingColors.WHOLE;
      return (red * GlobalMembersDrawingColors.CHANNEL + green) * GlobalMembersDrawingColors.CHANNEL + blue;
   }

   public void dispose() {
   }

}
