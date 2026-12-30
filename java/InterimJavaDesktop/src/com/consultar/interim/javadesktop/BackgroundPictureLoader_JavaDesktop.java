package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.concurrent.*;
import java.util.function.*;
import javax.swing.*;

public class BackgroundPictureLoader_JavaDesktop implements PictureLoader_JavaDesktop {

   @Override
   public void load(final Supplier<Image> picture, final Consumer<Image> onArrival) {
      CompletableFuture.supplyAsync(picture).thenAcceptAsync(onArrival, SwingUtilities::invokeLater);
   }

}
