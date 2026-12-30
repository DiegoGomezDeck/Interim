package com.consultar.interim.javadesktop;

import java.nio.file.*;
import java.util.*;

class DocumentViewerFake implements DocumentViewer_JavaDesktop {

   final List<Path> opened = new ArrayList<>();

   boolean isThere = true;

   @Override
   public boolean opens(final Path document) {
      opened.add(document);
      return isThere;
   }

}
