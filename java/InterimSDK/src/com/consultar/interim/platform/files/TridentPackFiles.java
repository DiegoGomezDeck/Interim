package com.consultar.interim.platform.files;

import com.consultar.interim.host.session.BlankTridentGeometry;
import com.consultar.interim.shared.BlankTridentPack;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class TridentPackFiles {

   private ArrayList<TridentPackFile> _packs;

   private static TridentPackFile createPackOf(final String source) {
      if (source.isEmpty()) {
         return null;
      }
      if (BlankTridentPack.isNamed(source)) {
         return new TridentPackFile(BlankTridentGeometry.named(source));
      }
      return new TridentPackFile(source);
   }

   public TridentPackFiles() {
      _packs = new ArrayList<>();
   }

   public TridentPackFiles(final List<String> sources) {
      this();
      for (final String source : sources) {
         add(TridentPackFiles.createPackOf(source));
      }
   }

   public void dispose() {
      for (TridentPackFile pack : _packs) {
         if (pack != null) {
            pack.dispose();
         }
      }
   }

   // public TridentPackFiles(final TridentPackFiles unused1) { /* no implementation */ }

   // public final TridentPackFiles operator=(final TridentPackFiles unused1) { /* no implementation */ }

   public final void add(TridentPackFile pack) {
      _packs.add(pack);
   }

   public final int drives() {
      return SharedConversions.toInt(_packs.size());
   }

   public final TridentPackFile pack(int drive) {
      return drive < drives() ? _packs.get(SharedConversions.toIndex(drive)) : null;
   }

}
