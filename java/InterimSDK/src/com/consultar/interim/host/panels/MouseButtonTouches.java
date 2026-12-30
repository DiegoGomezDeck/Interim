package com.consultar.interim.host.panels;

import com.consultar.interim.input.MouseButton;

public class MouseButtonTouches implements ButtonListener {

   private final MouseButtonListener _listener;
   private HeldTouches               _held;

   public MouseButtonTouches(MouseButtonListener listener) {
      _listener = listener;
      _held     = new HeldTouches();
   }

   public final void began(long touch, final PagePoint point, final MouseButtonsLayout layout) {
      final MouseButton button = layout.buttonAt(point);
      if (button != null) {
         _held.began(touch, button.getValue(), this);
      }
   }

   public final void ended(long touch) {
      _held.ended(touch, this);
   }

   @Override
   public void buttonDown(int button) {
      _listener.mouseButtonDown(MouseButton.forValue(button));
   }

   @Override
   public void buttonUp(int button) {
      _listener.mouseButtonUp(MouseButton.forValue(button));
   }

   public final boolean isHeld(MouseButton button) {
      return _held.isHeld(button.getValue());
   }

   public void dispose() {
   }

}
