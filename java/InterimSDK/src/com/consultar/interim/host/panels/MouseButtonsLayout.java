package com.consultar.interim.host.panels;

import com.consultar.interim.input.MouseButton;

public class MouseButtonsLayout {

   private static final double SPACING = 4;

   private final ButtonRowLayout _row;

   private static int columnOf(MouseButton button) {
      switch (button) {
         case RED:
            return 0;
         case YELLOW:
            return 1;
         case BLUE:
            return 2;
      }
      return 0;
   }

   public MouseButtonsLayout(final PageRect area) {
      _row = new ButtonRowLayout(area, GlobalMembersMouseButtonsLayout.BUTTONS, MouseButtonsLayout.SPACING);
   }

   public final PageRect frameOf(MouseButton button) {
      return _row.frameOf(MouseButtonsLayout.columnOf(button));
   }

   public final MouseButton buttonAt(final PagePoint point) {
      final Integer column = _row.columnAt(point);
      if (column == null) {
         return null;
      }
      return GlobalMembersMouseButtonsLayout.LEFT_TO_RIGHT[column];
   }

   public void dispose() {
   }

}
