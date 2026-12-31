package com.consultar.interim.host.room;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.audio.NoAudioSink;
import com.consultar.interim.host.input.Pointer;
import com.consultar.interim.input.PacedInput;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class RoomFocus implements MachineFocus {

   private final ArrayList<FocusableMachine> _machines;
   private final AudioSink                   _speaker;
   private final boolean                     _movesTheSpeaker;
   private NoAudioSink                       _silence;
   private NoMachine                         _noMachine;
   private FocusableMachine                  _focused;
   private boolean                           _isPaused;

   private FocusableMachine listener() {
      return _isPaused ? _noMachine : _focused;
   }

   private void connect(FocusableMachine machine, AudioSink sink) {
      if (_movesTheSpeaker) {
         machine.connectAudioSink(sink);
      }
   }

   private void focusOn(FocusableMachine machine) {
      _focused.input().pacer().releaseAll();
      connect(_focused, _silence);
      _focused = machine;
      connect(_focused, _speaker);
   }

   protected RoomFocus(final List<FocusableMachine> machines, AudioSink speaker, FocusableMachine focused) {
      _machines        = new ArrayList<>(machines);
      _speaker         = speaker;
      _movesTheSpeaker = true;
      _silence         = new NoAudioSink();
      _noMachine       = new NoMachine();
      _focused         = focused;
      _isPaused        = false;
      _focused.connectAudioSink(_speaker);
   }

   public RoomFocus(final List<FocusableMachine> machines) {
      _machines        = new ArrayList<>(machines);
      _speaker         = _silence;
      _movesTheSpeaker = false;
      _silence         = new NoAudioSink();
      _noMachine       = new NoMachine();
      _focused         = _noMachine;
      _isPaused        = false;
   }

   public RoomFocus(final List<FocusableMachine> machines, AudioSink speaker) {
      _machines        = new ArrayList<>(machines);
      _speaker         = speaker;
      _movesTheSpeaker = true;
      _silence         = new NoAudioSink();
      _noMachine       = new NoMachine();
      _focused         = _noMachine;
      _isPaused        = false;
   }

   // public RoomFocus(final RoomFocus unused1) { /* no implementation */ }

   // public final RoomFocus operator=(final RoomFocus unused1) { /* no implementation */ }

   @Override
   public void focus(int machine) {
      focusOn(_machines.get(SharedConversions.toIndex(machine)));
   }

   public final void overview() {
      focusOn(_noMachine);
   }

   public final void pause() {
      _focused.input().pacer().releaseAll();
      _isPaused = true;
   }

   public final void resume() {
      _isPaused = false;
   }

   public final PacedInput input() {
      return listener().input();
   }

   public final Pointer pointer() {
      return listener().pointer();
   }

   public final void paste(final String text) {
      _focused.input().paste(text);
   }

   public void dispose() {
   }

}
