package com.consultar.interim.host.room;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.host.input.Pointer;
import com.consultar.interim.input.PacedInput;

public interface FocusableMachine {

   void dispose();

   PacedInput input();

   Pointer pointer();

   void connectAudioSink(AudioSink sink);

}
