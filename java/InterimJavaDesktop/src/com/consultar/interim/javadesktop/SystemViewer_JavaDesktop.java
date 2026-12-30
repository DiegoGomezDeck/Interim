package com.consultar.interim.javadesktop;

import java.awt.*;
import java.io.*;
import java.nio.file.*;

public class SystemViewer_JavaDesktop implements DocumentViewer_JavaDesktop {

   private static boolean isThere() {
      return Desktop.isDesktopSupported() && Desktop.getDesktop().isSupported(Desktop.Action.OPEN);
   }

   private static boolean isOpened(final Path document) {
      try {
         Desktop.getDesktop().open(document.toFile());
         return true;
      }
      catch (final IOException noApplicationForIt) {
         return false;
      }
   }

   @Override
   public boolean opens(final Path document) {
      return isThere() && isOpened(document);
   }

}
