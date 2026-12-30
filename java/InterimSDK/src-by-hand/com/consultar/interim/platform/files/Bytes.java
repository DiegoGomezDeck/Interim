package com.consultar.interim.platform.files;

import java.nio.charset.*;
import java.util.*;

public class Bytes {

   private Bytes() {
   }

   public static List<Byte> ofText(final String text) {
      return listOf(text.getBytes(StandardCharsets.UTF_8));
   }

   public static String textOf(final List<Byte> bytes) {
      return new String(arrayOf(bytes), StandardCharsets.UTF_8);
   }

   public static List<Byte> part(final List<Byte> bytes, final int first, final int count) {
      return new ArrayList<>(bytes.subList(first, first + count));
   }

   public static byte[] arrayOf(final List<Byte> bytes) {
      final byte[] array = new byte[bytes.size()];
      int          index = 0;
      for (final byte each : bytes) {
         array[index++] = each;
      }
      return array;
   }

   public static List<Byte> listOf(final byte[] array) {
      final List<Byte> bytes = new ArrayList<>(array.length);
      for (final byte each : array) {
         bytes.add(each);
      }
      return bytes;
   }

}
