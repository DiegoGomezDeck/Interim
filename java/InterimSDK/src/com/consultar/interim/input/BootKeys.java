package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import java.util.List;

public class BootKeys implements KeyboardReadObserver {

   private final Keyboard _keyboard;
   private boolean[]      _held   = new boolean[61];
   private boolean[]      _unread = new boolean[4];

   private boolean wereRead() {
      for (int word = 0; word < Keyboard.WORDS; word++) {
         if (_unread[word]) {
            return false;
         }
      }
      return true;
   }

   private void release() {
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         if (_held[key]) {
            _keyboard.release(AltoKey.forValue(key));
            _held[key] = false;
         }
      }
   }

   public BootKeys(Keyboard keyboard) {
      _keyboard = keyboard;
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         _held[key] = false;
      }
      for (int word = 0; word < Keyboard.WORDS; word++) {
         _unread[word] = false;
      }
   }

   public final void hold(final List<AltoKey> keys) {
      for (final AltoKey key : keys) {
         _keyboard.press(key);
         _held[key.getValue()]          = true;
         _unread[_keyboard.wordOf(key)] = true;
      }
   }

   public final boolean areHeld() {
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         if (_held[key]) {
            return true;
         }
      }
      return false;
   }

   public final void releaseOnceRead() {
      if (wereRead()) {
         release();
      }
   }

   @Override
   public void keyboardWordRead(int word) {
      _unread[word] = false;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("held");
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         writer.appendBool(_held[key]);
      }
      writer.closeBlock();
      writer.openBlock("unread");
      for (int word = 0; word < Keyboard.WORDS; word++) {
         writer.appendBool(_unread[word]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("held", Keyboard.KEY_COUNT);
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         _held[key] = reader.nextBool(false);
      }
      reader.closeBlock();
      reader.openBlock("unread", Keyboard.WORDS);
      for (int word = 0; word < Keyboard.WORDS; word++) {
         _unread[word] = reader.nextBool(false);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
