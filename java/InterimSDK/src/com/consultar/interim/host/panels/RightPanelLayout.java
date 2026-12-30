package com.consultar.interim.host.panels;

public class RightPanelLayout {

   private static final double GRIP            = 18;
   private static final double MARGIN          = 8;
   private static final double TOP             = 6;
   private static final double CLOSE           = 44;
   private static final double NAME_GAP        = 4;
   private static final double TILE_GAP        = 6;
   private static final double TILE_HEIGHT     = 56;
   private static final double LOW_PANEL       = 500;
   private static final double LOW_TILE_HEIGHT = 44;
   private static final double BOTTOM          = 10;
   private static final int    MOST_IN_ROW     = 5;

   private final PageSize _panel;
   private final int      _tiles;
   private final double   _buttonReach;

   private double innerWidth() {
      return _panel.width() - RightPanelLayout.MARGIN;
   }

   private double tileHeight() {
      return _panel.height() <= RightPanelLayout.LOW_PANEL ? RightPanelLayout.LOW_TILE_HEIGHT : RightPanelLayout.TILE_HEIGHT;
   }

   private int rows() {
      return _tiles > RightPanelLayout.MOST_IN_ROW ? 2 : 1;
   }

   private int tilesInTheFirstRow() {
      return (_tiles + rows() - 1) / rows();
   }

   public RightPanelLayout(final PageSize panel, int tiles, double buttonReach) {
      _panel       = panel;
      _tiles       = tiles;
      _buttonReach = buttonReach;
   }

   public final PageRect headerFrame() {
      return new PageRect(-RightPanelLayout.GRIP, 0, _panel.width() + RightPanelLayout.GRIP, tileFrame(_tiles - 1).maxY() + RightPanelLayout.BOTTOM);
   }

   public final PageRect closeFrame() {
      return new PageRect(0, RightPanelLayout.TOP, RightPanelLayout.CLOSE, RightPanelLayout.CLOSE);
   }

   public final PageRect nameFrame() {
      final double left = closeFrame().maxX() + RightPanelLayout.NAME_GAP;
      return new PageRect(left, RightPanelLayout.TOP, innerWidth() - left, RightPanelLayout.CLOSE);
   }

   public final PageRect tileFrame(int tile) {
      final int    first   = tilesInTheFirstRow();
      final int    row     = tile / first;
      final int    column  = tile % first;
      final int    columns = row == 0 ? first : _tiles - first;
      final double width   = (innerWidth() - (columns - 1) * RightPanelLayout.TILE_GAP) / columns;
      return new PageRect(column * (width + RightPanelLayout.TILE_GAP),
            closeFrame().maxY() + RightPanelLayout.TILE_GAP + row * (tileHeight() + RightPanelLayout.TILE_GAP), width, tileHeight());
   }

   public final PageRect scrollFrame() {
      final double top = headerFrame().maxY();
      return new PageRect(0, top, _panel.width(), _panel.height() - top);
   }

   public final PageRect partsArea() {
      return new PageRect(0, RightPanelLayout.MARGIN, innerWidth(),
            scrollFrame().height() - 2 * RightPanelLayout.MARGIN - (hasPlaceForTheButton() ? _buttonReach : 0));
   }

   public final boolean hasPlaceForTheButton() {
      return _buttonReach <= scrollFrame().height();
   }

   public void dispose() {
   }

}
