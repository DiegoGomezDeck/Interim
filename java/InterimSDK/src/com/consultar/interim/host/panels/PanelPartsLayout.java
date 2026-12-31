package com.consultar.interim.host.panels;

import java.util.ArrayList;
import java.util.Arrays;

public class PanelPartsLayout {

   private static final double LEAST_HELP            = 200;
   private static final double PANEL_HEIGHTS_OF_INFO = 2.5;
   private static final int    PARTS                 = 4;

   private final PageRect  _area;
   private final PanelPart _appearance;
   private final PanelPart _info;
   private final PanelPart _help;
   private final PanelPart _usingInterim;

   private boolean hasAHelpOpen() {
      return _help.isOpen() || _usingInterim.isOpen();
   }

   private double heightForInfoAndHelp() {
      return _area.height() - (PanelPartsLayout.PARTS - 1) * PartsStack.GAP - PanelPartsLayout.PARTS * PanelPart.titleHeight()
            - _appearance.shownHeight();
   }

   private double mostInfo() {
      return _area.height() / PanelPartsLayout.PANEL_HEIGHTS_OF_INFO - PanelPart.titleHeight();
   }

   private boolean leavesTooLittleHelp() {
      return heightForInfoAndHelp() - Math.min(_info.shownHeight(), mostInfo()) < PanelPartsLayout.LEAST_HELP;
   }

   private PanelPart shownInfo() {
      final boolean isWhole = !_info.isOpen() || !hasAHelpOpen() || leavesTooLittleHelp();
      return isWhole ? _info : PanelPart.open(Math.min(_info.shownHeight(), mostInfo()));
   }

   private PanelPart shownHelp(final PanelPart help) {
      if (!help.isOpen()) {
         return help;
      }
      return PanelPart.open(leavesTooLittleHelp() ? Math.max(help.shownHeight(), PanelPartsLayout.LEAST_HELP)
            : heightForInfoAndHelp() - shownInfo().shownHeight());
   }

   private PageRect frame(int part) {
      final PageRect frame = new PartsStack(_area.width(),
            new ArrayList<>(Arrays.asList(_appearance, shownInfo(), shownHelp(_help), shownHelp(_usingInterim)))).frame(part);
      return new PageRect(_area.minX(), _area.minY() + frame.minY(), frame.width(), frame.height());
   }

   public PanelPartsLayout(final PageRect area, final PanelPart appearance, final PanelPart info, final PanelPart help,
                           final PanelPart usingInterim) {
      _area         = area;
      _appearance   = appearance;
      _info         = info;
      _help         = help;
      _usingInterim = usingInterim;
   }

   public final PageRect appearanceFrame() {
      return frame(0);
   }

   public final PageRect infoFrame() {
      return frame(1);
   }

   public final PageRect helpFrame() {
      return frame(2);
   }

   public final PageRect usingInterimFrame() {
      return frame(3);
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
