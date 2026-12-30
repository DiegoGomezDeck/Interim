package com.consultar.interim.javadesktop;

import com.consultar.interim.shared.*;

public class RunNames_JavaDesktop {

   private final RunFolder _folder;

   public RunNames_JavaDesktop(final RunFolder folder) {
      _folder = folder;
   }

   public Run run(final String name) {
      final String file = JSONFileName.fileOf(name);
      return RunJSON.read(file, _folder.text(file));
   }

}
