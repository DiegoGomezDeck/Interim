package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.ArrayList;
import java.util.List;
import com.consultar.interim.host.lobby.*;

public class LobbyRows_JavaDesktop {

   private final LobbyPage                  _page;
   private final List<LobbyRow_JavaDesktop> _rows  = new ArrayList<>();
   private LobbyCardsRow_JavaDesktop        _cards = null;

   public LobbyRows_JavaDesktop(final LobbyPage page, final Component[] parts) {
      _page = page;
      for (final Component part : parts) {
         if (part.isVisible()) {
            add(part);
         }
      }
   }

   private void add(final Component part) {
      if (part instanceof final LobbyCaption_JavaDesktop caption) {
         _rows.add(new LobbyCaptionRow_JavaDesktop(caption));
         _cards = null;
      }
      else {
         addCard((LobbyCardPanel_JavaDesktop) part);
      }
   }

   private void addCard(final LobbyCardPanel_JavaDesktop card) {
      if (_cards == null || _cards.isFullIn(_page)) {
         _cards = new LobbyCardsRow_JavaDesktop();
         _rows.add(_cards);
      }
      _cards.add(card);
   }

   public double height() {
      return _page.gap() + _rows.stream().mapToDouble(row -> row.heightIn(_page) + _page.gap()).sum();
   }

   public void place() {
      double top = _page.gap();
      for (final LobbyRow_JavaDesktop row : _rows) {
         row.placeAt(top, _page);
         top += row.heightIn(_page) + _page.gap();
      }
   }

}
