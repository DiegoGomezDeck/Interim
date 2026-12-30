package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.stream.*;
import com.consultar.interim.host.lobby.*;
import com.consultar.interim.host.panels.*;

public class LobbyToolsLayout_JavaDesktop implements LayoutManager {

   private static final int MARGIN = 12;

   private static PageSize sizeOf(final Dimension size) {
      return new PageSize(size.width, size.height);
   }

   private static WrappedRows rowsOf(final Container tools) {
      return new WrappedRows(tools.getParent().getWidth() - (2 * MARGIN), Stream.of(tools.getComponents()).map(tool -> sizeOf(tool.getPreferredSize())).collect(Collectors.toList()));
   }

   @Override
   public void addLayoutComponent(final String name, final Component component) {
   }

   @Override
   public void removeLayoutComponent(final Component component) {
   }

   @Override
   public Dimension preferredLayoutSize(final Container tools) {
      return new Dimension(tools.getParent().getWidth(), (int) Math.ceil(rowsOf(tools).height()) + (2 * MARGIN));
   }

   @Override
   public Dimension minimumLayoutSize(final Container tools) {
      return preferredLayoutSize(tools);
   }

   @Override
   public void layoutContainer(final Container tools) {
      final WrappedRows rows = rowsOf(tools);
      for (int tool = 0; tool < tools.getComponentCount(); tool++) {
         final PageRect frame = rows.frameOf(tool);
         tools.getComponent(tool).setBounds(MARGIN + (int) frame.minX(), MARGIN + (int) frame.minY(), (int) frame.width(), (int) frame.height());
      }
   }

}
