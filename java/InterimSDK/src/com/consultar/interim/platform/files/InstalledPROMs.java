package com.consultar.interim.platform.files;

import com.consultar.interim.host.session.SystemName;
import com.consultar.interim.shared.Run;

public class InstalledPROMs {

   private final String _resources;
   private final String _xeroxROMFolder;

   public InstalledPROMs(final String resources, final String xeroxROMFolder) {
      _resources      = resources;
      _xeroxROMFolder = xeroxROMFolder;
   }

   public static InstalledPROMs withContrAlto2sIn(final String resources, final String restricted) {
      return new InstalledPROMs(resources, restricted + GlobalMembersInstalledPROMs.CONTRALTO_2_ROM_FOLDER);
   }

   public final ROMFolderPROMs of(final Run run) {
      return new ROMFolderPROMs(run.romFolderIn(_resources, _xeroxROMFolder), SystemName.named(run.systemName()).promFolder());
   }

   public void dispose() {
   }

}
