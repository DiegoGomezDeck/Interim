package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.lobby.*;

public class LobbyCardsRow_JavaDesktop implements LobbyRow_JavaDesktop {

   private final List<LobbyCardPanel_JavaDesktop> _cards = new ArrayList<>();

   public void add(final LobbyCardPanel_JavaDesktop card) {
      _cards.add(card);
   }

   public boolean isFullIn(final LobbyPage page) {
      return _cards.size() == page.columns();
   }

   private LobbyCardShape shapeIn(final LobbyPage page) {
      return page.cardShape(_cards.stream().mapToDouble(card -> card.bodyHeightIn(page)).max().orElse(0));
   }

   @Override
   public double heightIn(final LobbyPage page) {
      return shapeIn(page).height();
   }

   @Override
   public void placeAt(final double top, final LobbyPage page) {
      final LobbyCardShape shape = shapeIn(page);
      double               left  = page.sideMargin();
      for (final LobbyCardPanel_JavaDesktop card : _cards) {
         card.take(shape);
         card.setBounds((int) left, (int) top, (int) shape.width(), (int) shape.height());
         left += shape.width() + page.gap();
      }
   }

}
