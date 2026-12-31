package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.screen.AntialiasedScaling;
import com.consultar.interim.host.screen.PixelPerfectScaling;

class GlobalMembersRoomStage {

   static final AntialiasedScaling  FILLING  = new AntialiasedScaling();
   static final PixelPerfectScaling WHOLE    = new PixelPerfectScaling();
   static final PageRect            NO_PAGE  = new PageRect(0, 0, 0, 0);
   static final int                 APART    = 1;
   static final int                 TOGETHER = -1;
   static final AltoDevice          DOVER    = new AltoDevice(DeviceKind.DOVER, "Dover");

}
