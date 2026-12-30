package com.consultar.interim.host.room;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.host.input.NoPointer;
import com.consultar.interim.host.input.Pointer;
import com.consultar.interim.input.InputDevices;
import com.consultar.interim.input.PacedInput;

public class NoMachine implements FocusableMachine {

   private InputDevices _devices;
   private PacedInput   _input;
   private NoPointer    _pointer;

   public NoMachine() {
      _devices = new InputDevices();
      _input   = new PacedInput(_devices);
      _pointer = new NoPointer();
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
   public void connectAudioSink(AudioSink unused1) {
   }

   public void dispose() {
   }

}
