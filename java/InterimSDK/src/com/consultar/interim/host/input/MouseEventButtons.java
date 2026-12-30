package com.consultar.interim.host.input;

import com.consultar.interim.input.MouseButton;

public class MouseEventButtons {

   private static final int BUTTONS = 3;

   private MouseButton[] _pressed = new MouseButton[3];

   private static MouseButton usualMouseButton(int button) {
      if (button == MouseEventButtons.AUXILIARY) {
         return MouseButton.YELLOW;
      }
      if (button == MouseEventButtons.SECONDARY) {
         return MouseButton.BLUE;
      }
      return MouseButton.RED;
   }

   private static MouseButton chosenMouseButton(int button, boolean optionKey) {
      if (button == MouseEventButtons.MAIN && optionKey) {
         return MouseButton.YELLOW;
      }
      return MouseEventButtons.usualMouseButton(button);
   }

   public static final int MAIN      = 0;
   public static final int AUXILIARY = 1;
   public static final int SECONDARY = 2;

   public MouseEventButtons() {
      for (int button = 0; button < MouseEventButtons.BUTTONS; button++) {
         _pressed[button] = MouseEventButtons.usualMouseButton(button);
      }
   }

   public static boolean isMouseButton(int button) {
      return button == MouseEventButtons.MAIN || button == MouseEventButtons.AUXILIARY || button == MouseEventButtons.SECONDARY;
   }

   public final MouseButton press(int button, boolean optionKey) {
      _pressed[button] = MouseEventButtons.chosenMouseButton(button, optionKey);
      return _pressed[button];
   }

   public final MouseButton release(int button) {
      final MouseButton released = _pressed[button];
      _pressed[button] = MouseEventButtons.usualMouseButton(button);
      return released;
   }

   public void dispose() {
   }

}
