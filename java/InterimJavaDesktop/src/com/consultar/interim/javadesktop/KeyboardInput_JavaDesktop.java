package com.consultar.interim.javadesktop;

import java.awt.event.*;

public class KeyboardInput_JavaDesktop extends KeyAdapter {

   private final ModifierKeys_JavaDesktop   _keys;
   private final PointerCapture_JavaDesktop _capture;

   public KeyboardInput_JavaDesktop(final ModifierKeys_JavaDesktop keys, final PointerCapture_JavaDesktop capture) {
      _keys    = keys;
      _capture = capture;
   }

   private static int usageOf(final KeyEvent event) {
      return HIDUsages_JavaDesktop.usageOf(event.getKeyCode(), event.getKeyLocation());
   }

   private static int leftUsageOf(final KeyEvent event) {
      return HIDUsages_JavaDesktop.usageOf(event.getKeyCode(), KeyEvent.KEY_LOCATION_LEFT);
   }

   private static int modifiersTrustedIn(final KeyEvent event) {
      return event.getModifiersEx() | ModifierKeys_JavaDesktop.maskOf(leftUsageOf(event));
   }

   private static boolean isOnNoSide(final KeyEvent event) {
      return (event.getKeyLocation() != KeyEvent.KEY_LOCATION_LEFT) && (event.getKeyLocation() != KeyEvent.KEY_LOCATION_RIGHT);
   }

   private boolean releasesAModifierOnNoSide(final KeyEvent event) {
      return isOnNoSide(event) && _keys.keyUpOnBothSides(leftUsageOf(event));
   }

   private static boolean isAModifierChangedOnAnUnknownSide(final KeyEvent event) {
      return (event.getKeyCode() == KeyEvent.VK_UNDEFINED) && (event.getKeyLocation() == KeyEvent.KEY_LOCATION_UNKNOWN);
   }

   private boolean takesAModifierChangedOnAnUnknownSide(final KeyEvent event) {
      return isAModifierChangedOnAnUnknownSide(event) && _keys.changedOnAnUnknownSide(event.getModifiersEx());
   }

   private boolean releasesThePointer(final KeyEvent event) {
      return (event.getKeyCode() == KeyEvent.VK_ESCAPE) && _capture.escapePressed();
   }

   @Override
   public void keyPressed(final KeyEvent event) {
      _keys.reconcileWith(modifiersTrustedIn(event));
      if (releasesThePointer(event) || _keys.keyDown(usageOf(event)) || takesAModifierChangedOnAnUnknownSide(event)) {
         event.consume();
      }
   }

   @Override
   public void keyReleased(final KeyEvent event) {
      _keys.reconcileWith(modifiersTrustedIn(event));
      if (_keys.keyUp(usageOf(event)) || releasesAModifierOnNoSide(event)) {
         event.consume();
      }
   }

}
