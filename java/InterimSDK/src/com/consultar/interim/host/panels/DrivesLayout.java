package com.consultar.interim.host.panels;

public class DrivesLayout {

   private static final int    DRIVES      = 2;
   private static final double SIDE        = 14;
   private static final double VALUES_LEFT = 68;
   private static final double TEXT        = 20;
   private static final double TEXT_GAP    = 6;
   private static final double BUTTON      = 44;
   private static final double BUTTON_GAP  = 8;
   private static final double DRIVE_GAP   = 12;
   private static final double BOTTOM      = 14;

   private final double _width;
   private final double _noteHeight;

   private static double topOf(int drive) {
      return drive * (DrivesLayout.TEXT + DrivesLayout.TEXT_GAP + DrivesLayout.BUTTON + DrivesLayout.DRIVE_GAP);
   }

   public DrivesLayout(double width, double noteHeight) {
      _width      = width;
      _noteHeight = noteHeight;
   }

   public static double textWidthIn(double width) {
      return width - 2 * DrivesLayout.SIDE;
   }

   public final double height() {
      return noteFrame().maxY() + DrivesLayout.BOTTOM;
   }

   public final PageRect labelFrame(int drive) {
      return new PageRect(DrivesLayout.SIDE, DrivesLayout.topOf(drive), DrivesLayout.VALUES_LEFT, DrivesLayout.TEXT);
   }

   public final PageRect packFrame(int drive) {
      return new PageRect(DrivesLayout.SIDE + DrivesLayout.VALUES_LEFT, DrivesLayout.topOf(drive),
            DrivesLayout.textWidthIn(_width) - DrivesLayout.VALUES_LEFT, DrivesLayout.TEXT);
   }

   public final PageRect firstButtonFrame(int drive, double buttonWidth) {
      return new PageRect(DrivesLayout.SIDE, DrivesLayout.topOf(drive) + DrivesLayout.TEXT + DrivesLayout.TEXT_GAP, buttonWidth, DrivesLayout.BUTTON);
   }

   public final PageRect buttonFrameAfter(final PageRect button, double buttonWidth) {
      return new PageRect(button.maxX() + DrivesLayout.BUTTON_GAP, button.minY(), buttonWidth, DrivesLayout.BUTTON);
   }

   public final PageRect noteFrame() {
      return new PageRect(DrivesLayout.SIDE, DrivesLayout.topOf(DrivesLayout.DRIVES), DrivesLayout.textWidthIn(_width), _noteHeight);
   }

   public void dispose() {
   }

}
