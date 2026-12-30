package com.consultar.interim.javadesktop;

import java.io.*;
import javax.sound.sampled.*;
import com.consultar.interim.shared.*;

public class AudioOutputs_JavaDesktop {

   private static final String SILENT = "The Alto plays no sound: ";

   private static AudioOutput_JavaDesktop playing(final PCMLines_JavaDesktop lines, final PrintStream notices) {
      try {
         final LineAudioOutput_JavaDesktop output = new LineAudioOutput_JavaDesktop(lines.open(SignedPCM16_JavaDesktop.formatAt(LineAudioOutput_JavaDesktop.FRAMES_PER_SECOND)));
         output.play();
         return output;
      }
      catch (final LineUnavailableException unavailable) {
         notices.println(SILENT + unavailable.getMessage());
         return new NoAudioOutput_JavaDesktop();
      }
   }

   public static AudioOutput_JavaDesktop of(final Room room, final PCMLines_JavaDesktop lines, final PrintStream notices) {
      if (!room.hasSound()) {
         return new NoAudioOutput_JavaDesktop();
      }
      return playing(lines, notices);
   }

}
