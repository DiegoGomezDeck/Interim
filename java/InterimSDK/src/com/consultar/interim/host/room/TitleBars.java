package com.consultar.interim.host.room;

public class TitleBars {

   private TitlePlace _above;
   private TitlePlace _turned;

   private TitleBars(final TitlePlace above, final TitlePlace turned) {
      _above  = above;
      _turned = turned;
   }

   public static TitleBars shown() {
      return new TitleBars(GlobalMembersTitleBars.ABOVE, GlobalMembersTitleBars.TURNED);
   }

   public static TitleBars hidden() {
      return new TitleBars(GlobalMembersTitleBars.HIDDEN_ABOVE, GlobalMembersTitleBars.HIDDEN_TURNED);
   }

   public static TitleBars onTheMonitors() {
      return new TitleBars(GlobalMembersTitleBars.ON_THE_MONITOR, GlobalMembersTitleBars.ON_THE_MONITOR);
   }

   public final TitlePlace above() {
      return _above;
   }

   public final TitlePlace turned() {
      return _turned;
   }

   public void dispose() {
   }

}
