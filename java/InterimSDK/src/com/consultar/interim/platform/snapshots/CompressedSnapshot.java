package com.consultar.interim.platform.snapshots;

import com.consultar.interim.platform.files.Deflater;
import com.consultar.interim.platform.files.Inflater;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.snapshot.Snapshot;
import com.consultar.interim.words.Conversions;
import java.util.ArrayList;
import java.util.List;

public class CompressedSnapshot {

   private static final int BYTE_BITS = 8;

   private final Snapshot _snapshot;

   public CompressedSnapshot() {
      _snapshot = new Snapshot();
   }

   public CompressedSnapshot(final List<Byte> compressed) {
      this();
      final List<Byte> bytes = Inflater.inflated(compressed);
      for (int high = 0; high + 1 < bytes.size(); high += 2) {
         _snapshot.append(Conversions.toUnsignedShort((bytes.get(high) & 0xFF) << CompressedSnapshot.BYTE_BITS | bytes.get(high + 1) & 0xFF));
      }
   }

   public void dispose() {
      if (_snapshot != null) {
         _snapshot.dispose();
      }
   }

   // public CompressedSnapshot(final CompressedSnapshot unused1) { /* no implementation */ }

   // public final CompressedSnapshot operator=(final CompressedSnapshot unused1) { /* no implementation */ }

   public final Snapshot snapshot() {
      return _snapshot;
   }

   public final List<Byte> bytes() {
      ArrayList<Byte> bytes = new ArrayList<>();
      for (int index = 0; index < _snapshot.size(); index++) {
         bytes.add(SharedConversions.toByte((_snapshot.word(index) & 0xFFFF) >> CompressedSnapshot.BYTE_BITS));
         bytes.add(SharedConversions.toByte(_snapshot.word(index) & 0xFFFF));
      }
      return Deflater.compressed(bytes);
   }

}
