package com.consultar.interim.host.panels;

public class PrintTrayLayout {

   private static final double SIDE   = 14;
   private static final double MARGIN = 12;
   private static final double SHEET  = 110;
   private static final double GAP    = 8;
   private static final double BUTTON = 44;

   private final double _width;

   private static double shareTop() {
      return PrintTrayLayout.MARGIN + PrintTrayLayout.SHEET + PrintTrayLayout.GAP;
   }

   public PrintTrayLayout(double width) {
      _width = width;
   }

   public static double height() {
      return PrintTrayLayout.shareTop() + PrintTrayLayout.BUTTON + PrintTrayLayout.MARGIN;
   }

   public final PageRect sheetsFrame() {
      return new PageRect(PrintTrayLayout.SIDE, PrintTrayLayout.MARGIN, _width - PrintTrayLayout.SIDE, PrintTrayLayout.SHEET);
   }

   public final PageRect sheetFrame(int sheet, double widthPerHeight) {
      final double width = PrintTrayLayout.SHEET * widthPerHeight;
      return new PageRect(sheet * (width + PrintTrayLayout.GAP), 0, width, PrintTrayLayout.SHEET);
   }

   public final PageRect shareFrame(double buttonWidth) {
      return new PageRect(PrintTrayLayout.SIDE, PrintTrayLayout.shareTop(), buttonWidth, PrintTrayLayout.BUTTON);
   }

   public void dispose() {
   }

}
