package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.List;
import java.util.function.*;

class PictureLoaderFake implements PictureLoader_JavaDesktop {

   static final PictureLoader_JavaDesktop AT_ONCE = (picture, onArrival) -> onArrival.accept(picture.get());

   private final List<Runnable> _asked = new ArrayList<>();

   @Override
   public void load(final Supplier<Image> picture, final Consumer<Image> onArrival) {
      _asked.add(() -> onArrival.accept(picture.get()));
   }

   int asked() {
      return _asked.size();
   }

   void arrive(final int request) {
      _asked.get(request).run();
   }

}
