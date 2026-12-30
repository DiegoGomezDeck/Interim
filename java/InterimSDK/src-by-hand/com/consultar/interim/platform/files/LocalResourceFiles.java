package com.consultar.interim.platform.files;

import java.nio.file.*;
import com.consultar.interim.shared.*;

public class LocalResourceFiles implements ResourceFiles {

   @Override
   public void dispose() {
   }

   @Override
   public final boolean exists(final String path) {
      return Files.isRegularFile(Paths.get(path));
   }

}
