package com.consultar.interim.host.panels;

public class ButtonRowLayout {

   private final PageRect _area;
   private final int      _buttons;
   private final double   _spacing;

   private double buttonWidth() {
      return (_area.width() - (_buttons + 1) * _spacing) / _buttons;
   }

   public ButtonRowLayout(final PageRect area, int buttons, double spacing) {
      _area    = area;
      _buttons = buttons;
      _spacing = spacing;
   }

   public final PageRect frameOf(int column) {
      final double left = _area.minX() + _spacing + column * (buttonWidth() + _spacing);
      return new PageRect(left, _area.minY() + _spacing, buttonWidth(), _area.height() - 2 * _spacing);
   }

   public final Integer columnAt(final PagePoint point) {
      for (int column = 0; column < _buttons; column++) {
         if (frameOf(column).contains(point)) {
            return column;
         }
      }
      return null;
   }

   public void dispose() {
   }

}
