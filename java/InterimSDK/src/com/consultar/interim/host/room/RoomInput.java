package com.consultar.interim.host.room;

import com.consultar.interim.host.input.HIDKeyCodes;
import com.consultar.interim.host.input.MouseEventButtons;
import com.consultar.interim.host.panels.AltoKeyListener;
import com.consultar.interim.host.panels.KeysetListener;
import com.consultar.interim.host.panels.MouseButtonListener;
import com.consultar.interim.input.AltoKey;
import com.consultar.interim.input.KeysetKey;
import com.consultar.interim.input.MouseButton;
import com.consultar.interim.shared.SharedConversions;
import java.util.TreeMap;

public class RoomInput implements AltoKeyListener, KeysetListener, MouseButtonListener {

   private static final int LEFT_OPTION  = 0xE2;
   private static final int RIGHT_OPTION = 0xE6;

   private final RoomFocus           _focus;
   private final RoomLock            _lock;
   private final HIDKeyCodes         _codes;
   private TreeMap<Integer, Boolean> _optionsDown;
   private TreeMap<Integer, Boolean> _commandsDown;
   private MouseEventButtons         _buttons;
   private double                    _owedX;
   private double                    _owedY;

   private static boolean isOption(int usage) {
      return usage == RoomInput.LEFT_OPTION || usage == RoomInput.RIGHT_OPTION;
   }

   public RoomInput(RoomFocus focus, RoomLock lock) {
      _focus        = focus;
      _lock         = lock;
      _codes        = new HIDKeyCodes();
      _optionsDown  = new TreeMap<>();
      _commandsDown = new TreeMap<>();
      _buttons      = new MouseEventButtons();
      _owedX        = 0;
      _owedY        = 0;
   }

   public final boolean keyDown(int usage) {
      if (RoomInput.isOption(usage)) {
         _optionsDown.put(usage, true);
      }
      if (_codes.isCommand(usage)) {
         _commandsDown.put(usage, true);
      }
      if (!_commandsDown.isEmpty()) {
         return false;
      }
      if (_codes.isAltoKey(usage)) {
         altoKeyDown(_codes.altoKey(usage));
         return true;
      }
      if (_codes.isKeysetKey(usage)) {
         keysetKeyDown(_codes.keysetKey(usage));
         return true;
      }
      return false;
   }

   public final boolean keyUp(int usage) {
      _optionsDown.remove(usage);
      _commandsDown.remove(usage);
      if (_codes.isAltoKey(usage)) {
         altoKeyUp(_codes.altoKey(usage));
         return true;
      }
      if (_codes.isKeysetKey(usage)) {
         keysetKeyUp(_codes.keysetKey(usage));
         return true;
      }
      return false;
   }

   @Override
   public void altoKeyDown(AltoKey key) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().keyDown(key);
      }
      finally {
         locked.unlock();
      }
   }

   @Override
   public void altoKeyUp(AltoKey key) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().keyUp(key);
      }
      finally {
         locked.unlock();
      }
   }

   @Override
   public void keysetKeyDown(KeysetKey key) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().keysetKeyDown(key);
      }
      finally {
         locked.unlock();
      }
   }

   @Override
   public void keysetKeyUp(KeysetKey key) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().keysetKeyUp(key);
      }
      finally {
         locked.unlock();
      }
   }

   public final void mouseMoved(double dx, double dy) {
      _owedX += dx;
      _owedY += dy;
   }

   public final boolean hasMotion() {
      return SharedConversions.truncated(_owedX) != 0 || SharedConversions.truncated(_owedY) != 0;
   }

   public final void handOverMotion() {
      final int x = SharedConversions.truncated(_owedX);
      final int y = SharedConversions.truncated(_owedY);
      _owedX -= x;
      _owedY -= y;
      if (x != 0 || y != 0) {
         final RoomLock locked = _lock;
         locked.lock();
         try {
            _focus.input().mouseMoved(x, y);
         }
         finally {
            locked.unlock();
         }
      }
   }

   @Override
   public void mouseButtonDown(MouseButton button) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().mouseButtonDown(button);
      }
      finally {
         locked.unlock();
      }
   }

   @Override
   public void mouseButtonUp(MouseButton button) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().mouseButtonUp(button);
      }
      finally {
         locked.unlock();
      }
   }

   public final void mouseButtonClicked(MouseButton button) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().mouseButtonClicked(button);
      }
      finally {
         locked.unlock();
      }
   }

   public final void buttonDown(int button) {
      if (MouseEventButtons.isMouseButton(button)) {
         mouseButtonDown(_buttons.press(button, !_optionsDown.isEmpty()));
      }
   }

   public final void buttonUp(int button) {
      if (MouseEventButtons.isMouseButton(button)) {
         mouseButtonUp(_buttons.release(button));
      }
   }

   public final void leftButtonDown() {
      buttonDown(MouseEventButtons.MAIN);
   }

   public final void leftButtonUp() {
      buttonUp(MouseEventButtons.MAIN);
   }

   public final void paste(final String text) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.paste(text);
      }
      finally {
         locked.unlock();
      }
   }

   public final void releaseAll() {
      _optionsDown.clear();
      _commandsDown.clear();
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.input().pacer().releaseAll();
      }
      finally {
         locked.unlock();
      }
   }

   public void dispose() {
   }

}
