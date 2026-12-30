package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import javax.sound.sampled.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.audio.*;

class SignedPCM16_JavaDesktopTest {

   private static final int FRAMES_PER_SECOND = 48000;
   private static final int WRITES            = 10000;
   private static final int BLOCK_FRAMES      = 512;

   private final float[] levels = new float[BLOCK_FRAMES];
   private final byte[]  block  = new byte[BLOCK_FRAMES * SignedPCM16_JavaDesktop.BYTES_PER_FRAME];

   private void writeManyBlocks() {
      for (int write = 0; write < WRITES; write++) {
         SignedPCM16_JavaDesktop.write(levels, BLOCK_FRAMES, block);
      }
   }

   private static byte[] bytesOf(final float... levels) {
      final byte[] bytes = new byte[levels.length * SignedPCM16_JavaDesktop.BYTES_PER_FRAME];
      SignedPCM16_JavaDesktop.write(levels, levels.length, bytes);
      return bytes;
   }

   private static byte[] bytesOfSample(final int sample) {
      return bytesOf(ResamplingAudioSink.level((short) sample));
   }

   @Test
   void itIsTheFormatOfTheLine16BitsSignedMonoLowByteFirst() {
      final AudioFormat format = SignedPCM16_JavaDesktop.formatAt(FRAMES_PER_SECOND);
      assertEquals(AudioFormat.Encoding.PCM_SIGNED, format.getEncoding());
      assertEquals(FRAMES_PER_SECOND, format.getSampleRate());
      assertEquals(16, format.getSampleSizeInBits());
      assertEquals(1, format.getChannels());
      assertEquals(SignedPCM16_JavaDesktop.BYTES_PER_FRAME, format.getFrameSize());
      assertFalse(format.isBigEndian());
   }

   @Test
   void itWritesEachAltoSampleAsItsDistanceFromMidscaleSoNoBitIsLost() {
      assertArrayEquals(new byte[] { 0, 0 }, bytesOfSample(0100000));
      assertArrayEquals(new byte[] { 0, (byte) 0x80 }, bytesOfSample(0));
      assertArrayEquals(new byte[] { (byte) 0xFF, 0x7F }, bytesOfSample(0177777));
      assertArrayEquals(new byte[] { 0, 0x40 }, bytesOfSample(0140000));
      assertArrayEquals(new byte[] { 1, 0 }, bytesOfSample(0100001));
      assertArrayEquals(new byte[] { (byte) 0xFF, (byte) 0xFF }, bytesOfSample(0077777));
   }

   @Test
   void itWritesEverySampleOfTheDACBackAsTheSampleLessMidscale() {
      for (int sample = 0; sample <= 0177777; sample++) {
         final byte[] bytes = bytesOfSample(sample);
         assertEquals(sample - 0100000, (short) ((bytes[1] << 8) | (bytes[0] & 0xFF)));
      }
   }

   @Test
   void itKeepsALevelOutOfRangeAtTheNearestEnd() {
      assertArrayEquals(new byte[] { (byte) 0xFF, 0x7F }, bytesOf(1.5f));
      assertArrayEquals(new byte[] { 0, (byte) 0x80 }, bytesOf(-1.5f));
   }

   @Test
   void itWritesOnlyTheFramesAskedFor() {
      final byte[] bytes = { 9, 9, 9, 9 };
      SignedPCM16_JavaDesktop.write(new float[] { 0.5f, 0.5f }, 1, bytes);
      assertArrayEquals(new byte[] { 0, 0x40, 9, 9 }, bytes);
   }

   @Test
   void writingMakesNoObject() {
      assertTrue(ThreadAllocation.allocatedBytesOf(this::writeManyBlocks) < WRITES);
   }

}
