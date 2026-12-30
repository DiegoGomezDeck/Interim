package com.consultar.interim.host.panels;

public class AltoCardLayout {

   private static final double WIDTH       = 393;
   private static final double INSETS      = 8;
   private static final double MARGIN      = 8;
   private static final double TOP         = 6;
   private static final double CLOSE       = 44;
   private static final double NAME_GAP    = 4;
   private static final double NAME_HEIGHT = 22;
   private static final double TILE_GAP    = 6;
   private static final double TILE_HEIGHT = 56;
   private static final double BOTTOM      = 10;

   private final double _width;
   private final double _statusHeight;
   private final int    _tiles;

   private double textsHeight() {
      return Math.max(AltoCardLayout.CLOSE, AltoCardLayout.NAME_HEIGHT + _statusHeight);
   }

   private double partsTop() {
      return headerFrame().maxY() + AltoCardLayout.MARGIN;
   }

   public static double widthIn(double pageWidth) {
      return Math.min(AltoCardLayout.WIDTH, pageWidth - AltoCardLayout.INSETS);
   }

   public AltoCardLayout(double width, double statusHeight, int tiles) {
      _width        = width;
      _statusHeight = statusHeight;
      _tiles        = tiles;
   }

   public final double heightWith(double partsHeight, double available) {
      return Math.min(available, partsTop() + partsHeight + AltoCardLayout.MARGIN);
   }

   public final PageRect headerFrame() {
      return new PageRect(0, 0, _width, tileFrame(0).maxY() + AltoCardLayout.BOTTOM);
   }

   public final PageRect closeFrame() {
      return new PageRect(AltoCardLayout.MARGIN, AltoCardLayout.TOP, AltoCardLayout.CLOSE, AltoCardLayout.CLOSE);
   }

   public final PageRect nameFrame() {
      final double left = closeFrame().maxX() + AltoCardLayout.NAME_GAP;
      return new PageRect(left, AltoCardLayout.TOP + (textsHeight() - AltoCardLayout.NAME_HEIGHT - _statusHeight) / 2,
            _width - AltoCardLayout.MARGIN - left, AltoCardLayout.NAME_HEIGHT);
   }

   public final PageRect statusFrame() {
      final PageRect name = nameFrame();
      return new PageRect(name.minX(), name.maxY(), name.width(), _statusHeight);
   }

   public final PageRect tileFrame(int tile) {
      final double width = (_width - 2 * AltoCardLayout.MARGIN - (_tiles - 1) * AltoCardLayout.TILE_GAP) / _tiles;
      return new PageRect(AltoCardLayout.MARGIN + tile * (width + AltoCardLayout.TILE_GAP),
            AltoCardLayout.TOP + textsHeight() + AltoCardLayout.TILE_GAP, width, AltoCardLayout.TILE_HEIGHT);
   }

   public final PageRect partsFrame(double height) {
      return new PageRect(AltoCardLayout.MARGIN, partsTop(), _width - 2 * AltoCardLayout.MARGIN,
            Math.max(0.0, height - partsTop() - AltoCardLayout.MARGIN));
   }

   public void dispose() {
   }

}
