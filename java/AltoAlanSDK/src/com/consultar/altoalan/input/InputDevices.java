package com.consultar.altoalan.input;

import com.consultar.altoalan.cpu.Mouse;
import com.consultar.altoalan.memory.IOArea;

public class InputDevices implements IOArea {

   private static final short UNMAPPED = (short) 0;

   private Keyboard      _keyboard;
   private UTILIN        _utilin;
   private OrganKeyboard _organKeyboard;
   private MouseMotion   _mouseMotion;

   public InputDevices() {
      _keyboard      = new Keyboard();
      _utilin        = new UTILIN();
      _organKeyboard = new OrganKeyboard();
      _mouseMotion   = new MouseMotion();
   }

   @Override
   public short read(int address) {
      if (Keyboard.isKBDAD(address)) {
         return _keyboard.read(address);
      }
      if (UTILIN.isUTILIN(address)) {
         return _utilin.read();
      }
      if (OrganKeyboard.isOrganKeyboard(address)) {
         return _organKeyboard.read();
      }
      return InputDevices.UNMAPPED;
   }

   @Override
   public void write(int address, short word) {
   }

   public final Mouse mouse() {
      return _mouseMotion;
   }

   public final void keyDown(AltoKey key) {
      _keyboard.press(key);
   }

   public final void keyUp(AltoKey key) {
      _keyboard.release(key);
   }

   public final void mouseButtonDown(MouseButton button) {
      _utilin.pressButton(button);
   }

   public final void mouseButtonUp(MouseButton button) {
      _utilin.releaseButton(button);
   }

   public final void keysetKeyDown(KeysetKey key) {
      _utilin.pressKeysetKey(key);
   }

   public final void keysetKeyUp(KeysetKey key) {
      _utilin.releaseKeysetKey(key);
   }

   public final void mouseMoved(int dx, int dy) {
      _mouseMotion.move(dx, dy);
   }

   public void dispose() {
   }

}
