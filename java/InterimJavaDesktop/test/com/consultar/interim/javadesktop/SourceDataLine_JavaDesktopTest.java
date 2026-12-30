package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import javax.sound.sampled.*;
import org.junit.jupiter.api.*;

class SourceDataLine_JavaDesktopTest {

   private static final AudioFormat NO_MIXER_PLAYS = new AudioFormat(AudioFormat.Encoding.PCM_FLOAT, 1, 64, 11, 88, 1, true);

   @Test
   void aFormatNoMixerPlaysIsRefusedAsALineThatIsNotAvailableSoTheAltoRunsSilent() {
      assertThrows(LineUnavailableException.class, () -> SourceDataLine_JavaDesktop.opened(NO_MIXER_PLAYS));
   }

}
