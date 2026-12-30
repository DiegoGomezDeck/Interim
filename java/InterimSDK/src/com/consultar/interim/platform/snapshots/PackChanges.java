package com.consultar.interim.platform.snapshots;

import com.consultar.interim.platform.files.Bytes;
import com.consultar.interim.platform.files.PackImage;
import com.consultar.interim.platform.hashing.CRC32;
import java.util.List;

public class PackChanges {

   private NamedBlocks _blocks;

   private static List<Byte> checksumOf(final PackImage pack) {
      CRC32 checksum = new CRC32();
      for (int sector = 0; sector < pack.geometry().sectorCount(); sector++) {
         checksum.add(pack.imageOf(sector));
      }
      return Bytes.ofText(Integer.toUnsignedString(checksum.value()));
   }

   public PackChanges(final PackImage original, final PackImage changed) {
      _blocks = new NamedBlocks();
      _blocks.add(GlobalMembersPackChanges.ORIGINAL, PackChanges.checksumOf(original));
      for (int sector = 0; sector < original.geometry().sectorCount(); sector++) {
         final List<Byte> image = changed.imageOf(sector);
         if (!image.equals(original.imageOf(sector))) {
            _blocks.add(String.valueOf(sector), image);
         }
      }
   }

   public PackChanges(final List<Byte> bytes) {
      _blocks = new NamedBlocks(bytes);
   }

   public final boolean areOf(final PackImage pack) {
      return _blocks.at(GlobalMembersPackChanges.ORIGINAL).equals(PackChanges.checksumOf(pack));
   }

   public final void applyTo(PackImage original) {
      for (int sector = 0; sector < original.geometry().sectorCount(); sector++) {
         final String name = String.valueOf(sector);
         if (_blocks.has(name)) {
            original.replace(sector, _blocks.at(name));
         }
      }
   }

   public final List<Byte> bytes() {
      return _blocks.bytes();
   }

   public void dispose() {
   }

}
