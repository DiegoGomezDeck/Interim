package com.consultar.interim.platform.snapshots;

import com.consultar.interim.platform.files.Bytes;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class NamedBlocks {

   private static final int LENGTH_BYTES = 4;
   private static final int BYTE_BITS    = 8;

   private TreeMap<String, List<Byte>> _blocks;

   private static void append(final List<Byte> part, List<Byte> bytes) {
      for (int shift = (NamedBlocks.LENGTH_BYTES - 1) * NamedBlocks.BYTE_BITS; shift >= 0; shift -= NamedBlocks.BYTE_BITS) {
         bytes.add(SharedConversions.toByte(SharedConversions.toInt(part.size() >> shift)));
      }
      bytes.addAll(part);
   }

   private static List<Byte> partAt(final List<Byte> bytes, int at) {
      final int first = at + NamedBlocks.LENGTH_BYTES;
      if (first > bytes.size() || NamedBlocks.lengthAt(bytes, at) > bytes.size() - first) {
         throw new IllegalStateException("the snapshot is cut short");
      }
      return Bytes.part(bytes, first, NamedBlocks.lengthAt(bytes, at));
   }

   private static int lengthAt(final List<Byte> bytes, int at) {
      int length = 0;
      for (int index = at; index < at + NamedBlocks.LENGTH_BYTES; index++) {
         length = (length << NamedBlocks.BYTE_BITS) | bytes.get(index) & 0xFF;
      }
      return length;
   }

   public NamedBlocks() {
      _blocks = new TreeMap<>();
   }

   public NamedBlocks(final NamedBlocks that) {
      _blocks = new TreeMap<>(that._blocks);
   }

   public NamedBlocks(final List<Byte> bytes) {
      _blocks = new TreeMap<>();
      int at = 0;
      while (at < bytes.size()) {
         final List<Byte> name    = NamedBlocks.partAt(bytes, at);
         final int        blockAt = at + NamedBlocks.LENGTH_BYTES + name.size();
         final List<Byte> block   = NamedBlocks.partAt(bytes, blockAt);
         add(Bytes.textOf(name), block);
         at = blockAt + NamedBlocks.LENGTH_BYTES + block.size();
      }
   }

   public final void add(final String name, final List<Byte> block) {
      _blocks.put(name, new ArrayList<>(block));
   }

   public final void remove(final String name) {
      _blocks.remove(name);
   }

   public final boolean has(final String name) {
      return _blocks.containsKey(name);
   }

   public final List<Byte> at(final String name) {
      if (!has(name)) {
         throw new IllegalStateException("the snapshot has no " + name);
      }
      return _blocks.get(name);
   }

   public final List<Byte> bytes() {
      ArrayList<Byte> bytes = new ArrayList<>();
      for (final Map.Entry<String, List<Byte>> block : _blocks.entrySet()) {
         NamedBlocks.append(Bytes.ofText(block.getKey()), bytes);
         NamedBlocks.append(block.getValue(), bytes);
      }
      return bytes;
   }

   public void dispose() {
   }

}
