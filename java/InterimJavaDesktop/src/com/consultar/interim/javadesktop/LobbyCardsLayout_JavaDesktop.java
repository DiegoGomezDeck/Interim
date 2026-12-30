package com.consultar.interim.javadesktop;

import java.awt.*;
import javax.swing.*;
import com.consultar.interim.host.lobby.*;
import com.consultar.interim.host.panels.*;

public class LobbyCardsLayout_JavaDesktop implements LayoutManager {

   private static LobbyPage pageOf(final Container cards) {
      final Container viewport = SwingUtilities.getAncestorOfClass(JViewport.class, cards);
      return new LobbyPage(new PageSize(viewport.getWidth(), viewport.getHeight()));
   }

   @Override
   public void addLayoutComponent(final String name, final Component component) {
   }

   @Override
   public void removeLayoutComponent(final Component component) {
   }

   @Override
   public Dimension preferredLayoutSize(final Container cards) {
      final LobbyPage page = pageOf(cards);
      return new Dimension((int) (page.cardWidth() + (2 * page.sideMargin())), (int) new LobbyRows_JavaDesktop(page, cards.getComponents()).height());
   }

   @Override
   public Dimension minimumLayoutSize(final Container cards) {
      return preferredLayoutSize(cards);
   }

   @Override
   public void layoutContainer(final Container cards) {
      new LobbyRows_JavaDesktop(pageOf(cards), cards.getComponents()).place();
   }

}
