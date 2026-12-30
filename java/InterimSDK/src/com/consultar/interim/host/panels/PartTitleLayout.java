package com.consultar.interim.host.panels;

public class PartTitleLayout {

   private static final double SIDE    = 14;
   private static final double ICON    = 20;
   private static final double CHEVRON = 16;
   private static final double GAP     = 10;

   private final double _width;

   private static PageRect centred(double left, double side) {
      return new PageRect(left, (PanelPart.titleHeight() - side) / 2, side, side);
   }

   private double nameLeft() {
      return iconFrame().maxX() + PartTitleLayout.GAP;
   }

   private double textsEnd() {
      return chevronFrame().minX() - PartTitleLayout.GAP;
   }

   public PartTitleLayout(double width) {
      _width = width;
   }

   public final PageRect iconFrame() {
      return PartTitleLayout.centred(PartTitleLayout.SIDE, PartTitleLayout.ICON);
   }

   public final PageRect nameFrame(double nameWidth) {
      return new PageRect(nameLeft(), 0, Math.min(nameWidth, textsEnd() - nameLeft()), PanelPart.titleHeight());
   }

   public final PageRect detailFrame(double nameWidth) {
      final double left = nameFrame(nameWidth).maxX() + PartTitleLayout.GAP;
      return new PageRect(left, 0, Math.max(0.0, textsEnd() - left), PanelPart.titleHeight());
   }

   public final PageRect chevronFrame() {
      return PartTitleLayout.centred(_width - PartTitleLayout.SIDE - PartTitleLayout.CHEVRON, PartTitleLayout.CHEVRON);
   }

   public void dispose() {
   }

}
