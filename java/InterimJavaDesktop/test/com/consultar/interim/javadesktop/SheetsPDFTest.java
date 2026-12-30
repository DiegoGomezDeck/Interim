package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.util.*;
import java.util.zip.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.printing.*;

class SheetsPDFTest {

   private static class Bytes implements ByteSink {

      private final ByteArrayOutputStream _bytes = new ByteArrayOutputStream();

      @Override
      public void dispose() {
      }

      @Override
      public void add(final int value) {
         _bytes.write(value);
      }

   }

   @Test
   void theTwoSheetsWithInkOfTheTestInCppGiveTheSameBytesInJava() {
      final PrintedPage first = new PrintedPage();
      first.setBitsPerInch(384);
      first.setWord(0, 0, (short) 0100000);
      final PrintedPage second = new PrintedPage();
      second.setBitsPerInch(350);
      second.setWord(PrintedPage.SCANLINES - 1, PrintedPage.SCANLINE_WORDS - 1, (short) 1);
      final Bytes sink = new Bytes();
      SheetsPDF.write(List.of(first, second), sink);
      final byte[] pdf = sink._bytes.toByteArray();
      final CRC32  crc = new CRC32();
      crc.update(pdf);
      assertEquals(3589230, pdf.length);
      assertEquals(0xA42FB1C4L, crc.getValue());
   }

}
