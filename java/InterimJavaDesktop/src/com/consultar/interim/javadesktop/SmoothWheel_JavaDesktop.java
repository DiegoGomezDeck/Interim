package com.consultar.interim.javadesktop;

import java.awt.event.*;
import javax.swing.*;

public final class SmoothWheel_JavaDesktop implements MouseWheelListener {

   private static final double POINTS_OF_A_UNIT = 10;

   private final JScrollBar _bar;
   private double           _pending = 0;

   private SmoothWheel_JavaDesktop(final JScrollBar bar) {
      _bar = bar;
   }

   public static JScrollPane on(final JScrollPane scroll) {
      scroll.setWheelScrollingEnabled(false);
      scroll.addMouseWheelListener(new SmoothWheel_JavaDesktop(scroll.getVerticalScrollBar()));
      return scroll;
   }

   @Override
   public void mouseWheelMoved(final MouseWheelEvent event) {
      if (!event.isShiftDown()) {
         move(event.getPreciseWheelRotation() * event.getScrollAmount() * POINTS_OF_A_UNIT);
      }
   }

   private void move(final double points) {
      _pending += points;
      final int whole = (int) Math.round(_pending);
      _pending -= whole;
      _bar.setValue(_bar.getValue() + whole);
   }

}
