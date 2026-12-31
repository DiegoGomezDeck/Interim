package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.Objects;

public class TypingPlace {

   private static final double HYTYPE_WIDTH   = 597;
   private static final double SHEET_LEFT     = 150;
   private static final double SHEET_WIDTH    = 300;
   private static final double SHEET_SHAPE    = 11 / 8.5;
   private static final double BLANK_AT_TOP   = 51;
   private static final double UNDER_THE_LINE = 10;
   private static final double ROLLER         = 96;
   private static final double HIGHEST        = 260;
   private static final double EDGE           = 10;
   private static final double SLOT_LEFT      = 60;
   private static final double SLOT_TOP       = 128;
   private static final double SLOT_WIDTH     = 477;
   private static final double SLOT_HEIGHT    = 46;
   private static final double CARRIAGE_TOP   = 136;
   private static final double CARRIAGE_WIDTH = 40;
   private static final double CARRIAGE_HIGH  = 30;

   private int      _machine;
   private PageRect _hyType;
   private double   _ceiling;
   private double   _unit;

   private PageRect inUnits(double x, double y, double width, double height) {
      return new PageRect(_hyType.minX() + x * _unit, _hyType.minY() + y * _unit, width * _unit, height * _unit);
   }

   public TypingPlace(int machine, final PageRect hyType, double ceiling) {
      _machine = machine;
      _hyType  = hyType;
      _ceiling = ceiling;
      _unit    = hyType.width() / TypingPlace.HYTYPE_WIDTH;
   }

   public final int machine() {
      return _machine;
   }

   public final PageRect opening() {
      final PageRect highest = inUnits(TypingPlace.SHEET_LEFT - TypingPlace.EDGE, -TypingPlace.HIGHEST,
                                       TypingPlace.SHEET_WIDTH + 2 * TypingPlace.EDGE, TypingPlace.HIGHEST + TypingPlace.ROLLER);
      final double   top     = Math.max(_ceiling, highest.minY());
      return new PageRect(highest.minX(), top, highest.width(), highest.maxY() - top);
   }

   public final PageRect sheet() {
      return inUnits(TypingPlace.SHEET_LEFT, TypingPlace.ROLLER - TypingPlace.UNDER_THE_LINE - TypingPlace.BLANK_AT_TOP, TypingPlace.SHEET_WIDTH,
                     TypingPlace.BLANK_AT_TOP + TypingPlace.SHEET_WIDTH * TypingPlace.SHEET_SHAPE);
   }

   public final PageRect inked() {
      return inUnits(TypingPlace.SHEET_LEFT, TypingPlace.ROLLER - TypingPlace.UNDER_THE_LINE, TypingPlace.SHEET_WIDTH,
                     TypingPlace.SHEET_WIDTH * TypingPlace.SHEET_SHAPE);
   }

   public final PageRect slot() {
      return inUnits(TypingPlace.SLOT_LEFT, TypingPlace.SLOT_TOP, TypingPlace.SLOT_WIDTH, TypingPlace.SLOT_HEIGHT);
   }

   public final PageRect carriage() {
      return inUnits(TypingPlace.SHEET_LEFT - TypingPlace.CARRIAGE_WIDTH / 2, TypingPlace.CARRIAGE_TOP, TypingPlace.CARRIAGE_WIDTH,
                     TypingPlace.CARRIAGE_HIGH);
   }

   public final double travel() {
      return TypingPlace.SHEET_WIDTH * _unit;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof TypingPlace)) {
         return false;
      }
      final TypingPlace other = (TypingPlace) object;
      return _machine == other._machine && _hyType.equals(other._hyType) && _ceiling == other._ceiling && _unit == other._unit;
   }

   @Override
   public int hashCode() {
      int hash = Integer.hashCode(_machine);
      hash = 31 * hash + Objects.hashCode(_hyType);
      hash = 31 * hash + Double.hashCode(_ceiling + 0.0);
      hash = 31 * hash + Double.hashCode(_unit + 0.0);
      return hash;
   }

   public void dispose() {
   }

}
