package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import com.consultar.interim.audio.*;
import com.consultar.interim.host.input.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.input.*;

class AltoInputSpy implements FocusableMachine {

   private static final int UTILIN  = 0177030;
   private static final int KBDAD   = 0177034;
   private static final int SETTLES = 20;

   private final InputDevices _devices = new InputDevices();
   private final PacedInput   _input   = new PacedInput(_devices);
   private final NoPointer    _pointer = new NoPointer();

   final RoomInput roomInput;
   AudioSink       audioSink = null;

   AltoInputSpy() {
      roomInput = new RoomInput(new SingleMachineFocus(this, new NoAudioSink()), new NoRoomLock());
   }

   private void settle() {
      for (int settle = 0; settle < SETTLES; settle++) {
         _input.elapse((int) InputPacer.HOLD_CYCLES);
      }
   }

   void assertButtonsDown(final MouseButton... buttons) {
      final InputDevices expected = new InputDevices();
      for (final MouseButton button : buttons) {
         expected.mouseButtonDown(button);
      }
      settle();
      assertEquals(expected.read(UTILIN), _devices.read(UTILIN), "the mouse buttons down are " + Arrays.toString(buttons));
   }

   void assertKeysDown(final AltoKey... keys) {
      final InputDevices expected = new InputDevices();
      for (final AltoKey key : keys) {
         expected.keyDown(key);
      }
      settle();
      for (int word = 0; word < Keyboard.WORDS; word++) {
         assertEquals(expected.read(KBDAD + word), _devices.read(KBDAD + word), "the keys down are " + Arrays.toString(keys));
      }
   }

   void assertMouseMoved(final int dx, final int dy) {
      roomInput.mouseMoved(-dx, -dy);
      assertFalse(roomInput.hasMotion(), "the mouse moved by (" + dx + ", " + dy + ")");
   }

   void assertMouseAtRest() {
      assertTrue(_input.mouseHand().isAtRest());
   }

   @Override
   public void dispose() {
   }

   @Override
   public PacedInput input() {
      return _input;
   }

   @Override
   public Pointer pointer() {
      return _pointer;
   }

   @Override
   public void connectAudioSink(final AudioSink sink) {
      audioSink = sink;
   }

}
