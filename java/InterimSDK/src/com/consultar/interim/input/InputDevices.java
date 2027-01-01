package com.consultar.interim.input;

import com.consultar.interim.memory.IOArea;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class InputDevices implements IOArea {

   private Keyboard      _keyboard;
   private UTILIN        _utilin;
   private XBUS          _xbus;
   private OrganKeyboard _organKeyboard;
   private AIMMouse      _mouse;

   protected static final short UNMAPPED = (short) 0;

   protected InputDevices(short utilinIdle) {
      _keyboard      = new Keyboard();
      _utilin        = new UTILIN(utilinIdle);
      _xbus          = new XBUS();
      _organKeyboard = new OrganKeyboard();
      _mouse         = new AIMMouse();
   }

   public InputDevices() {
      _keyboard      = new Keyboard();
      _utilin        = new UTILIN();
      _xbus          = new XBUS();
      _organKeyboard = new OrganKeyboard();
      _mouse         = new AIMMouse();
   }

   @Override
   public short read(int address) {
      if (Keyboard.isKBDAD(address)) {
         return _keyboard.read(address);
      }
      if (UTILIN.isUTILIN(address)) {
         return _utilin.read();
      }
      if (XBUS.isXBUS(address)) {
         return _xbus.read();
      }
      if (OrganKeyboard.isOrganKeyboard(address)) {
         return _organKeyboard.read();
      }
      return InputDevices.UNMAPPED;
   }

   @Override
   public void write(int address, short word) {
   }

   public final Keyboard keyboard() {
      return _keyboard;
   }

   public final AIMMouse mouse() {
      return _mouse;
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

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("keyboard");
      _keyboard.saveTo(writer);
      writer.closeSection();
      writer.openSection("UTILIN");
      _utilin.saveTo(writer);
      writer.closeSection();
      writer.openSection("mouse");
      _mouse.saveTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("keyboard");
      _keyboard.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("UTILIN");
      _utilin.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("mouse");
      _mouse.restoreFrom(reader);
      reader.closeSection();
   }

   public void dispose() {
   }

}
