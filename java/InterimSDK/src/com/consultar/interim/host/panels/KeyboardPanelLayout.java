package com.consultar.interim.host.panels;

public class KeyboardPanelLayout {

   private static final double SPACING        = 4;
   private static final double ROW_SHARE      = 52.0 / 256;
   private static final double CLOSE_COLUMNS  = 2;
   private static final double BUTTON_COLUMNS = 2.5;
   private static final double PASTE_COLUMN   = 2;
   private static final double COMMAND_COLUMN = 5;
   private static final double MOUSE_COLUMN   = 8;
   private static final double NARROW         = 700;

   private final PageRect _area;

   private double rowHeight() {
      return KeyboardPanelLayout.ROW_SHARE * _area.height();
   }

   private double keyWidth() {
      return new AltoKeyboardLayout(keysArea()).keyWidth();
   }

   private PageRect buttonFrame(double column, double columns) {
      return new PageRect(_area.minX() + column * keyWidth() + KeyboardPanelLayout.SPACING, _area.minY() + KeyboardPanelLayout.SPACING,
            columns * keyWidth() - KeyboardPanelLayout.SPACING, rowHeight() - 2 * KeyboardPanelLayout.SPACING);
   }

   public KeyboardPanelLayout(final PageRect area) {
      _area = area;
   }

   public final boolean hasRoomForDetails() {
      return _area.width() > KeyboardPanelLayout.NARROW;
   }

   public final PageRect keysArea() {
      return new PageRect(_area.minX(), _area.minY() + rowHeight(), _area.width(), _area.height() - rowHeight());
   }

   public final PageRect closeFrame() {
      return buttonFrame(0, KeyboardPanelLayout.CLOSE_COLUMNS);
   }

   public final PageRect pasteFrame() {
      return buttonFrame(KeyboardPanelLayout.PASTE_COLUMN, KeyboardPanelLayout.BUTTON_COLUMNS);
   }

   public final PageRect commandFrame() {
      return buttonFrame(KeyboardPanelLayout.COMMAND_COLUMN, KeyboardPanelLayout.BUTTON_COLUMNS);
   }

   public final PageRect mouseButtonsArea() {
      final double left = KeyboardPanelLayout.MOUSE_COLUMN * keyWidth();
      return new PageRect(_area.minX() + left, _area.minY(), _area.width() - left, rowHeight());
   }

   public void dispose() {
   }

}
