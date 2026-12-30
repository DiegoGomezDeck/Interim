package com.consultar.interim.platform.hashing;

import java.util.*;
import com.consultar.interim.platform.files.*;

public class CRC32 {

   private final java.util.zip.CRC32 _register = new java.util.zip.CRC32();

   public final void add(final List<Byte> bytes) {
      _register.update(Bytes.arrayOf(bytes));
   }

   public final int value() {
      return (int) _register.getValue();
   }

   public void dispose() {
   }

}
