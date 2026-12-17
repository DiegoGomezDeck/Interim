package com.consultar.altoalan.input;

public class KeySchedule {

   public static final int  CAPACITY        = 64;
   private static final int STROKES_PER_KEY = 2;

   private final InputDevices _devices;
   private final int          _firstCycle;
   private final int          _downCycles;
   private final int          _upCycles;
   private AltoKey[]          _keys = new AltoKey[64];
   private int                _keyCount;
   private int                _nextStroke;

   private static boolean isKeyDown(int stroke) {
      return stroke % KeySchedule.STROKES_PER_KEY == 0;
   }

   private int strokeCycle(int stroke) {
      final int keyDownCycle = _firstCycle + stroke / KeySchedule.STROKES_PER_KEY * (_downCycles + _upCycles);
      return KeySchedule.isKeyDown(stroke) ? keyDownCycle : keyDownCycle + _downCycles;
   }

   private void play(int stroke) {
      final AltoKey key = _keys[stroke / KeySchedule.STROKES_PER_KEY];
      if (KeySchedule.isKeyDown(stroke)) {
         _devices.keyDown(key);
         return;
      }
      _devices.keyUp(key);
   }

   public KeySchedule(InputDevices devices, int firstCycle, int downCycles, int upCycles) {
      _devices    = devices;
      _firstCycle = firstCycle;
      _downCycles = downCycles;
      _upCycles   = upCycles;
      _keyCount   = 0;
      _nextStroke = 0;
   }

   public final void type(AltoKey key) {
      if (_keyCount == KeySchedule.CAPACITY) {
         throw new RuntimeException("a KeySchedule holds 64 keys");
      }
      _keys[_keyCount] = key;
      _keyCount++;
   }

   public final void playUntil(int cycle) {
      while (_nextStroke < _keyCount * KeySchedule.STROKES_PER_KEY && strokeCycle(_nextStroke) <= cycle) {
         play(_nextStroke);
         _nextStroke++;
      }
   }

   public void dispose() {
   }

}
