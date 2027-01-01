package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class DriveUnderTheDesk {

   private static final double DESK_WIDTH        = 490;
   private static final double LEFT_OF_THE_MOUSE = 190;
   private static final double LAMP              = 18;
   private static final double LEAST_LAMP        = 6.4;
   private static final double GAP               = 3;
   private static final double WIDEST_NAME       = 150;
   private static final double LARGEST_NAME      = 12;

   private PageRect      _desk;
   private double        _unit;
   private AltoDevice    _drive;
   private DeviceLetters _letters;

   private double nameWidth() {
      return _letters.widthOf(_drive.name());
   }

   private double lampSide() {
      return Math.max(DriveUnderTheDesk.LEAST_LAMP, Math.min(DriveUnderTheDesk.LAMP * _unit, _letters.height()));
   }

   private double left() {
      return _desk.minX() + DriveUnderTheDesk.LEFT_OF_THE_MOUSE * _unit - (lampSide() + DriveUnderTheDesk.GAP + nameWidth()) / 2;
   }

   private PageRect onTheFront(double left, double width, double height) {
      return new PageRect(left, _desk.maxY() - (_letters.height() + height) / 2, width, height);
   }

   public DriveUnderTheDesk(final AltoFrames alto, final AltoDevice drive) {
      _desk    = alto.body();
      _unit    = alto.body().width() / DriveUnderTheDesk.DESK_WIDTH;
      _drive   = drive;
      _letters = DeviceLetters.fitting(drive.name(), DriveUnderTheDesk.WIDEST_NAME * _unit, DriveUnderTheDesk.LARGEST_NAME);
   }

   public final PageRect lamp() {
      return onTheFront(left(), lampSide(), lampSide());
   }

   public final DrawnDevice drawn() {
      return new DrawnDevice(_drive, lamp(), onTheFront(lamp().maxX() + DriveUnderTheDesk.GAP, nameWidth(), _letters.height()));
   }

   public void dispose() {
   }

}
