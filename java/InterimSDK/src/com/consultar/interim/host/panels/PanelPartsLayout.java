package com.consultar.interim.host.panels;

import java.util.ArrayList;
import java.util.Arrays;

public class PanelPartsLayout {

   private static final double LEAST_HELP                   = 200;
   private static final double PANEL_HEIGHTS_OF_DESCRIPTION = 2.5;
   private static final int    PARTS                        = 3;

   private final PageRect  _area;
   private final PanelPart _description;
   private final PanelPart _help;
   private final PanelPart _usingInterim;

   private boolean hasAHelpOpen() {
      return _help.isOpen() || _usingInterim.isOpen();
   }

   private double heightForDescriptionAndHelp() {
      return _area.height() - (PanelPartsLayout.PARTS - 1) * PartsStack.GAP - PanelPartsLayout.PARTS * PanelPart.titleHeight();
   }

   private double mostDescription() {
      return _area.height() / PanelPartsLayout.PANEL_HEIGHTS_OF_DESCRIPTION - PanelPart.titleHeight();
   }

   private boolean leavesTooLittleHelp() {
      return heightForDescriptionAndHelp() - Math.min(_description.shownHeight(), mostDescription()) < PanelPartsLayout.LEAST_HELP;
   }

   private PanelPart shownDescription() {
      final boolean isWhole = !_description.isOpen() || !hasAHelpOpen() || leavesTooLittleHelp();
      return isWhole ? _description : PanelPart.open(Math.min(_description.shownHeight(), mostDescription()));
   }

   private PanelPart shownHelp(final PanelPart help) {
      if (!help.isOpen()) {
         return help;
      }
      return PanelPart.open(leavesTooLittleHelp() ? Math.max(help.shownHeight(), PanelPartsLayout.LEAST_HELP)
            : heightForDescriptionAndHelp() - shownDescription().shownHeight());
   }

   private PageRect frame(int part) {
      final PageRect frame = new PartsStack(_area.width(),
            new ArrayList<>(Arrays.asList(shownDescription(), shownHelp(_help), shownHelp(_usingInterim)))).frame(part);
      return new PageRect(_area.minX(), _area.minY() + frame.minY(), frame.width(), frame.height());
   }

   public PanelPartsLayout(final PageRect area, final PanelPart description, final PanelPart help, final PanelPart usingInterim) {
      _area         = area;
      _description  = description;
      _help         = help;
      _usingInterim = usingInterim;
   }

   public final PageRect descriptionFrame() {
      return frame(0);
   }

   public final PageRect helpFrame() {
      return frame(1);
   }

   public final PageRect usingInterimFrame() {
      return frame(2);
   }

   public final double bottom() {
      return usingInterimFrame().maxY();
   }

   public final boolean isLongerThanItsArea() {
      return hasAHelpOpen() ? leavesTooLittleHelp() : bottom() > _area.maxY();
   }

   public void dispose() {
   }

}
