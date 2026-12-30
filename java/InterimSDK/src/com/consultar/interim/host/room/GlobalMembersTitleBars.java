package com.consultar.interim.host.room;

class GlobalMembersTitleBars {

   static final TitleAbove        ABOVE          = new TitleAbove();
   static final TurnedTitle       TURNED         = new TurnedTitle();
   static final HiddenTitle       HIDDEN_ABOVE   = new HiddenTitle(GlobalMembersTitleBars.ABOVE);
   static final HiddenTitle       HIDDEN_TURNED  = new HiddenTitle(GlobalMembersTitleBars.TURNED);
   static final TitleOnTheMonitor ON_THE_MONITOR = new TitleOnTheMonitor();

}
