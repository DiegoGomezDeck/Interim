package com.consultar.interim.host.audio;

import java.util.ArrayList;
import java.util.List;

public class SoundMixer implements SoundSource {

   private static final float LOUDEST = 1.0f;

   private final ArrayList<SoundSource> _sources;

   private static float playable(float level) {
      return Math.max(-SoundMixer.LOUDEST, Math.min(SoundMixer.LOUDEST, level));
   }

   public SoundMixer(final List<SoundSource> sources) {
      _sources = new ArrayList<>(sources);
   }

   @Override
   public float nextLevel() {
      float sum = 0.0f;
      for (SoundSource source : _sources) {
         sum += source.nextLevel();
      }
      return SoundMixer.playable(sum);
   }

   public void dispose() {
   }

}
