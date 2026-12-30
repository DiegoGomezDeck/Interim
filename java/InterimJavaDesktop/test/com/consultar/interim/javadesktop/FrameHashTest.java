package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.display.*;
import com.consultar.interim.host.screen.*;

class FrameHashTest {

   @Test
   void noWordsHashToTheOffsetBasisOfFNV1a() {
      assertEquals(0x811C9DC5, new FrameHash().hash());
   }

   @Test
   void aWordIsHashedHighByteFirstAsTheBytesOfAB() {
      final FrameHash hash = new FrameHash();
      hash.addWord16((short) 0x6162);
      assertEquals(0x4D2505CA, hash.hash());
   }

   @Test
   void aFrameIsHashedScanlineByScanlineWordByWord() {
      final FrameBuffer frame = new FrameBuffer();
      frame.drawWord(0, 0, (short) 0);
      final FrameHash expected = new FrameHash();
      expected.addWord16((short) 0);
      for (int word = 1; word < (FrameBuffer.HEIGHT * FrameBuffer.SCANLINE_WORDS); word++) {
         expected.addWord16((short) 0177777);
      }
      assertEquals(expected.hash(), FrameHash.of(new FrameBufferScreen(frame)));
   }

}
