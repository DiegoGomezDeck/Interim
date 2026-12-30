package com.consultar.interim.javadesktop;

import com.consultar.interim.host.lobby.*;

public class LobbyCaptionRow_JavaDesktop implements LobbyRow_JavaDesktop {

   private final LobbyCaption_JavaDesktop _caption;

   public LobbyCaptionRow_JavaDesktop(final LobbyCaption_JavaDesktop caption) {
      _caption = caption;
   }

   @Override
   public double heightIn(final LobbyPage page) {
      return _caption.getPreferredSize().height;
   }

   @Override
   public void placeAt(final double top, final LobbyPage page) {
      final double width = (page.columns() * (page.cardWidth() + page.gap())) - page.gap();
      _caption.setBounds((int) page.sideMargin(), (int) top, (int) width, (int) heightIn(page));
   }

}
