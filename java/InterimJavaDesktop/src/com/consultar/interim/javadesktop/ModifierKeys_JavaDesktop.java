package com.consultar.interim.javadesktop;

import static java.awt.event.InputEvent.*;

import java.util.*;
import com.consultar.interim.host.room.*;

public class ModifierKeys_JavaDesktop {

   private static final int   LEFT_CONTROL = 0xE0;
   private static final int[] MASKS        = { CTRL_DOWN_MASK, SHIFT_DOWN_MASK, ALT_DOWN_MASK | ALT_GRAPH_DOWN_MASK, META_DOWN_MASK };
   private static final int   KINDS        = MASKS.length;
   private static final int   MODIFIERS    = 2 * KINDS;

   private final RoomInput _input;
   private final boolean[] _down         = new boolean[MODIFIERS];
   private final boolean[] _sidesUnknown = new boolean[KINDS];

   public ModifierKeys_JavaDesktop(final RoomInput input) {
      _input = input;
   }

   private static boolean isModifier(final int usage) {
      return (usage >= LEFT_CONTROL) && (usage < (LEFT_CONTROL + MODIFIERS));
   }

   private static int kindOf(final int usage) {
      return (usage - LEFT_CONTROL) % KINDS;
   }

   private static int otherSideOf(final int usage) {
      return LEFT_CONTROL + (((usage - LEFT_CONTROL) + KINDS) % MODIFIERS);
   }

   public static int maskOf(final int usage) {
      return isModifier(usage) ? MASKS[kindOf(usage)] : 0;
   }

   private void mark(final int usage, final boolean down) {
      if (isModifier(usage)) {
         _down[usage - LEFT_CONTROL] = down;
      }
   }

   public boolean keyDown(final int usage) {
      mark(usage, true);
      return _input.keyDown(usage);
   }

   private boolean isDown(final int kind) {
      return _down[kind] || _down[kind + KINDS];
   }

   public boolean keyUp(final int usage) {
      if (isModifier(usage) && _sidesUnknown[kindOf(usage)]) {
         _sidesUnknown[kindOf(usage)] = false;
         keyUp(otherSideOf(usage));
      }
      mark(usage, false);
      return _input.keyUp(usage);
   }

   public boolean keyUpOnBothSides(final int leftUsage) {
      if (!isModifier(leftUsage)) {
         return false;
      }
      final boolean left  = keyUp(leftUsage);
      final boolean right = keyUp(otherSideOf(leftUsage));
      return left || right;
   }

   public void reconcileWith(final int modifiersEx) {
      for (int usage = LEFT_CONTROL; usage < (LEFT_CONTROL + MODIFIERS); usage++) {
         if (_down[usage - LEFT_CONTROL] && ((modifiersEx & maskOf(usage)) == 0)) {
            keyUp(usage);
         }
      }
   }

   private boolean isOneSideDown(final int kind) {
      return _down[kind] != _down[kind + KINDS];
   }

   private int sideUpOf(final int kind) {
      return LEFT_CONTROL + (_down[kind] ? kind + KINDS : kind);
   }

   private boolean isDownIn(final int modifiersEx, final int kind) {
      return ((modifiersEx & MASKS[kind]) != 0) && isDown(kind);
   }

   private int kindsDownIn(final int modifiersEx) {
      int kinds = 0;
      for (int kind = 0; kind < KINDS; kind++) {
         if (isDownIn(modifiersEx, kind)) {
            kinds++;
         }
      }
      return kinds;
   }

   private void forgetTheSidesOfTheKindsDownIn(final int modifiersEx) {
      for (int kind = 0; kind < KINDS; kind++) {
         if (isDownIn(modifiersEx, kind)) {
            _sidesUnknown[kind] = true;
         }
      }
   }

   private int firstKindDownIn(final int modifiersEx) {
      int kind = 0;
      while (!isDownIn(modifiersEx, kind)) {
         kind++;
      }
      return kind;
   }

   public boolean changedOnAnUnknownSide(final int modifiersEx) {
      forgetTheSidesOfTheKindsDownIn(modifiersEx);
      if (kindsDownIn(modifiersEx) != 1) {
         return false;
      }
      final int kind = firstKindDownIn(modifiersEx);
      return isOneSideDown(kind) && keyDown(sideUpOf(kind));
   }

   public void releaseAll() {
      Arrays.fill(_down, false);
      Arrays.fill(_sidesUnknown, false);
      _input.releaseAll();
   }

}
