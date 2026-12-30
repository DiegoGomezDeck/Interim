package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;

class GlobalMembersAltoDrawing {

   static final int       INK                 = DrawingColors.INK;
   static final int       CREAM               = DrawingColors.CREAM;
   static final int       CHARCOAL            = DrawingColors.CHARCOAL;
   static final int       KEY                 = DrawingColors.KEY;
   static final double    OUTLINE             = 2;
   static final double    THIN                = 0.5;
   static final double    SCREEN_WIDTH        = 210;
   static final double    WIDTH               = 490;
   static final double    DESK_HEIGHT         = 600;
   static final double    WHOLE_HEIGHT        = 979;
   static final PageRect  MONITOR             = new PageRect(90, 0, 310, 385);
   static final PageRect  BEZEL               = new PageRect(114, 21, 262, 328);
   static final PagePoint SCREEN              = new PagePoint(140, 45);
   static final PageRect  BASE_OF_THE_MONITOR = new PageRect(10, 322, 470, 170);
   static final PageRect  KEYBOARD            = new PageRect(25, 391, 440, 134);
   static final PageRect  MOUSE               = new PageRect(382, 529, 50, 56);
   static final PageRect  TOP                 = new PageRect(0, 430, GlobalMembersAltoDrawing.WIDTH, 163);
   static final PageRect  EDGE_OF_THE_TOP     = new PageRect(0, 589, GlobalMembersAltoDrawing.WIDTH, 11);
   static final PageRect  CABINET             = new PageRect(0, 589, GlobalMembersAltoDrawing.WIDTH, 390);
   static final PageRect  CASE                = new PageRect(0, 589, GlobalMembersAltoDrawing.WIDTH, 356);
   static final PageRect  PLATFORM            = new PageRect(0, 943, GlobalMembersAltoDrawing.WIDTH, 14);
   static final PageRect  WHEEL               = new PageRect(28, 955, 34, 24);
   static final PageRect  ONLY_DRIVE          = new PageRect(8, 619, 474, 134);
   static final PageRect  SECOND_DRIVE        = new PageRect(8, 615, 474, 134);
   static final PageRect  LOWER_DRIVE         = new PageRect(8, 755, 474, 134);
   static final double    VENT_GAP            = 16;
   static final double    VENT_PITCH          = 15.5;
   static final double    SLOT_PITCH          = 65;
   static final int       SLOTS               = 6;
   static final double    KEY_PITCH           = GlobalMembersAltoDrawing.KEYBOARD.width() / 19;
   static final double    CABLE               = 4;

}
