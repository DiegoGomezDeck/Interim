package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.charset.*;
import java.util.*;
import javax.sound.sampled.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.audio.*;
import com.consultar.interim.shared.*;

class AudioOutputs_JavaDesktopTest {

   private final List<AudioFormat>     formats = new ArrayList<>();
   private final BlockingPCMLine       line    = new BlockingPCMLine();
   private final ByteArrayOutputStream errors  = new ByteArrayOutputStream();
   private final PrintStream           notices = new PrintStream(errors, true, StandardCharsets.UTF_8);

   private static Run runWith(final String sound) {
      return RunJSON.read("sound.json", "{\"drive0\": null, \"system\": \"Alto II XM\", \"controlRAM\": \"1K\"" + sound + "}");
   }

   private PCMLine_JavaDesktop opened(final AudioFormat format) {
      formats.add(format);
      return line;
   }

   private static PCMLine_JavaDesktop refused(final AudioFormat format) throws LineUnavailableException {
      throw new LineUnavailableException("no sound card");
   }

   private AudioOutput_JavaDesktop outputOf(final String sound) {
      return AudioOutputs_JavaDesktop.of(new Room(runWith(sound)), this::opened, notices);
   }

   @Test
   void aRunWithNoSoundDeviceOpensNoLineAndItsAltoWritesIntoNoAudioSink() {
      final AudioOutput_JavaDesktop output = outputOf("");
      assertInstanceOf(NoAudioOutput_JavaDesktop.class, output);
      assertInstanceOf(NoAudioSink.class, output.sink());
      assertEquals(List.of(), formats);
      assertEquals("", errors.toString(StandardCharsets.UTF_8));
   }

   @Test
   void aRunThatPlaysTheAudioDACOpensALineOf16BitSignedMonoFramesAt48KHz() {
      outputOf(", \"playsAudioDAC\": true");
      assertEquals(1, formats.size());
      assertTrue(formats.getFirst().matches(SignedPCM16_JavaDesktop.formatAt(48000)));
   }

   @Test
   void aRunWithALoudspeakerOnItsUtilityPortOpensALineToo() {
      final AudioOutput_JavaDesktop output = outputOf(", \"utilityPort\": \"loudspeaker\"");
      assertInstanceOf(LineAudioOutput_JavaDesktop.class, output);
      assertInstanceOf(LockedAudioSink_JavaDesktop.class, output.sink());
      assertEquals(1, formats.size());
   }

   @Test
   void aRoomOpensALineWhenOneOfItsAltosHasSound() {
      final Room room = RoomJSON.read("sounds.json", "{\"machines\": [{\"label\": \"Quiet\", \"drive0\": null}, {\"label\": \"Loud\", \"drive0\": null, \"playsAudioDAC\": true}]}");
      assertInstanceOf(LineAudioOutput_JavaDesktop.class, AudioOutputs_JavaDesktop.of(room, this::opened, notices));
      assertEquals(1, formats.size());
   }

   @Test
   void withoutALineTheWindowStillRunsSilentAndSaysWhy() {
      final AudioOutput_JavaDesktop output = AudioOutputs_JavaDesktop.of(new Room(runWith(", \"playsAudioDAC\": true")), AudioOutputs_JavaDesktopTest::refused, notices);
      assertInstanceOf(NoAudioOutput_JavaDesktop.class, output);
      assertEquals("The Alto plays no sound: no sound card" + System.lineSeparator(), errors.toString(StandardCharsets.UTF_8));
   }

}
