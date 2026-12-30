package com.consultar.interim.host.panels;

public class PanelPart {

   private static final double TITLE_HEIGHT = 44;

   private boolean _isOpen;
   private double  _shownHeight;

   private PanelPart(boolean isOpen, double shownHeight) {
      _isOpen      = isOpen;
      _shownHeight = shownHeight;
   }

   public static PanelPart open(double shownHeight) {
      return new PanelPart(true, shownHeight);
   }

   public static PanelPart folded() {
      return new PanelPart(false, 0);
   }

   public static double titleHeight() {
      return PanelPart.TITLE_HEIGHT;
   }

   public final boolean isOpen() {
      return _isOpen;
   }

   public final double shownHeight() {
      return _shownHeight;
   }

   public final double height() {
      return PanelPart.TITLE_HEIGHT + _shownHeight;
   }

   public void dispose() {
   }

}
