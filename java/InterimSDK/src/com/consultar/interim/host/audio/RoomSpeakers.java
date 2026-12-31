package com.consultar.interim.host.audio;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class RoomSpeakers implements SoundSource {

   private ArrayList<ResamplingAudioSink> _speakers;
   private FocusLoudness                  _loudness;

   public RoomSpeakers(int altos, int framesPerSecond) {
      _speakers = new ArrayList<>();
      _loudness = new FocusLoudness();
      for (int alto = 0; alto < altos; alto++) {
         _speakers.add(new ResamplingAudioSink(framesPerSecond));
      }
   }

   // public RoomSpeakers(final RoomSpeakers unused1) { /* no implementation */ }

   // public final RoomSpeakers operator=(final RoomSpeakers unused1) { /* no implementation */ }

   public void dispose() {
      for (ResamplingAudioSink speaker : _speakers) {
         if (speaker != null) {
            speaker.dispose();
         }
      }
   }

   public final AudioSink speakerOf(int alto) {
      return _speakers.get(SharedConversions.toIndex(alto));
   }

   public final void focus(int alto) {
      _loudness.focus(alto);
   }

   @Override
   public float nextLevel() {
      float sum = 0;
      for (int alto = 0; alto < SharedConversions.toInt(_speakers.size()); alto++) {
         sum += _speakers.get(SharedConversions.toIndex(alto)).nextLevel() * _loudness.of(alto);
      }
      return sum;
   }

}
