package com.consultar.interim.platform.snapshots;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.system.AltoSystem;
import com.consultar.interim.words.Conversions;
import java.util.ArrayList;
import java.util.List;

public class KeptPROMs implements PROMImages {

   private NamedBlocks _images;

   private void keep(final String prom, final PROMImages images) {
      ArrayList<Byte> image = new ArrayList<>();
      for (int address = 0; address < images.size(prom); address++) {
         image.add(SharedConversions.toByte(Conversions.toInt(images.read(prom, address))));
      }
      _images.add(prom, image);
   }

   public KeptPROMs(final AltoSystem system, final PROMImages images) {
      _images = new NamedBlocks();
      for (int prom = 0; prom < system.proms(); prom++) {
         keep(system.prom(prom), images);
      }
      keep(system.dispatchPROMChip().prom(), images);
   }

   public KeptPROMs(final KeptPROMs that) {
      _images = new NamedBlocks(that._images);
   }

   public KeptPROMs(final List<Byte> bytes) {
      _images = new NamedBlocks(bytes);
   }

   @Override
   public int size(final String prom) {
      return SharedConversions.toInt(_images.at(prom).size());
   }

   @Override
   public int read(final String prom, int address) {
      return _images.at(prom).get(SharedConversions.toIndex(address)) & 0xFF;
   }

   public final List<Byte> bytes() {
      return _images.bytes();
   }

   public void dispose() {
   }

}
