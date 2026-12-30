package com.consultar.interim.platform.files;

import java.nio.file.*;
import com.consultar.interim.cpu.*;

public class ROMFolderPROMs implements PROMImages {

   private final Path           _systemFolder;
   private final PROMImageFiles _system;
   private final PROMImageFiles _shared;

   public ROMFolderPROMs(final String romFolder, final String systemFolder) {
      _systemFolder = Paths.get(romFolder, systemFolder);
      _system       = new PROMImageFiles(_systemFolder.toString());
      _shared       = new PROMImageFiles(romFolder);
   }

   private PROMImageFiles filesOf(final String prom) {
      return Files.isRegularFile(_systemFolder.resolve(prom)) ? _system : _shared;
   }

   @Override
   public void dispose() {
   }

   @Override
   public final int size(final String prom) {
      return filesOf(prom).size(prom);
   }

   @Override
   public final int read(final String prom, final int address) {
      return filesOf(prom).read(prom, address);
   }

}
