package com.consultar.interim.host.lobby;

import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.shared.SharedConversions;

public class LobbyPage {

   private static final double WIDEST           = 1240;
   private static final double COMPACT_WIDTH    = 700;
   private static final double COMPACT_HEIGHT   = 500;
   private static final double CARD_WIDTH       = 240;
   private static final double SMALL_CARD_WIDTH = 160;
   private static final double GAP              = 20;
   private static final double COMPACT_GAP      = 10;
   private static final double MARGIN           = 24;
   private static final double COMPACT_MARGIN   = 12;

   private final PageSize _page;

   private double margin() {
      return isCompact() ? LobbyPage.COMPACT_MARGIN : LobbyPage.MARGIN;
   }

   private double contentWidth() {
      return Math.max(0.0, Math.min(_page.width(), LobbyPage.WIDEST) - 2 * margin());
   }

   private double narrowestCard() {
      return isCompact() ? LobbyPage.SMALL_CARD_WIDTH : LobbyPage.CARD_WIDTH;
   }

   public LobbyPage(final PageSize page) {
      _page = page;
   }

   public final boolean isCompact() {
      return _page.width() <= LobbyPage.COMPACT_WIDTH || _page.height() <= LobbyPage.COMPACT_HEIGHT;
   }

   public final boolean hasItsToolsInARow() {
      return _page.height() <= LobbyPage.COMPACT_HEIGHT && _page.width() > _page.height();
   }

   public final double gap() {
      return isCompact() ? LobbyPage.COMPACT_GAP : LobbyPage.GAP;
   }

   public final double sideMargin() {
      return (_page.width() - contentWidth()) / 2;
   }

   public final int columns() {
      return Math.max(1, SharedConversions.truncated((contentWidth() + gap()) / (narrowestCard() + gap())));
   }

   public final double cardWidth() {
      return Math.floor((contentWidth() - (columns() - 1) * gap()) / columns());
   }

   public final LobbyCardShape cardShape(double bodyHeight) {
      return isCompact() ? LobbyCardShape.small(cardWidth(), bodyHeight) : LobbyCardShape.large(cardWidth(), bodyHeight);
   }

   public void dispose() {
   }

}
