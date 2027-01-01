package com.consultar.interim.host.panels;

public class PanelThicknesses {

   private static final double KEYBOARD_PANEL           = 270;
   private static final double LOW_KEYBOARD_PANEL       = 200;
   private static final double LOWEST_WHOLE_PAGE        = 500;
   private static final double KEYSET_PANEL             = 290;
   private static final double KEYSET_ROW               = 94;
   private static final double KEYBOARD_PANEL_PER_WIDTH = 0.6;
   private static final double KEYSET_PANEL_PER_WIDTH   = 0.45;
   private static final double NARROWEST_IPAD           = 500;
   private static final double RIGHT_PANEL_ON_AN_IPAD   = 0.5;
   private static final double LEAST_ON_AN_IPAD         = 360;
   private static final double RIGHT_PANEL_ON_AN_IPHONE = 0.9;
   private static final double MOST_OF_THE_ROOM         = 0.6;
   private static final double SETUP_MARGIN             = 8;

   private final PageSize _page;

   private boolean isLow() {
      return _page.height() < PanelThicknesses.LOWEST_WHOLE_PAGE;
   }

   private boolean isNarrowAndUpright() {
      return _page.width() < PanelThicknesses.NARROWEST_IPAD && _page.height() > _page.width();
   }

   private double atMost(double thickness, double perWidth) {
      return Math.min(thickness, perWidth * _page.width());
   }

   public PanelThicknesses(final PageSize page) {
      _page = page;
   }

   public final double keyboardPanel() {
      return atMost(isLow() ? PanelThicknesses.LOW_KEYBOARD_PANEL : PanelThicknesses.KEYBOARD_PANEL, PanelThicknesses.KEYBOARD_PANEL_PER_WIDTH);
   }

   public final double keysetPanel() {
      return keysetSide() == Edge.BOTTOM ? PanelThicknesses.KEYSET_ROW
            : atMost(PanelThicknesses.KEYSET_PANEL, PanelThicknesses.KEYSET_PANEL_PER_WIDTH);
   }

   public final Edge keysetSide() {
      return isNarrowAndUpright() ? Edge.BOTTOM : Edge.LEFT;
   }

   public final double rightPanel() {
      final double shortSide = Math.min(_page.width(), _page.height());
      return shortSide < PanelThicknesses.NARROWEST_IPAD ? PanelThicknesses.RIGHT_PANEL_ON_AN_IPHONE * shortSide
            : Math.max(PanelThicknesses.LEAST_ON_AN_IPAD, PanelThicknesses.RIGHT_PANEL_ON_AN_IPAD * shortSide);
   }

   public final double setupPanel(boolean isEntering) {
      return isEntering && rightPanelCoversTheRoom() ? _page.width() + EdgePanels.OVERLAY_GRIP - PanelThicknesses.SETUP_MARGIN : rightPanel();
   }

   public final boolean rightPanelCoversTheRoom() {
      return rightPanel() > PanelThicknesses.MOST_OF_THE_ROOM * _page.width();
   }

   public void dispose() {
   }

}
