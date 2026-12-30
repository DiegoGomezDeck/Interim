package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.function.*;

public interface PictureLoader_JavaDesktop {

   void load(final Supplier<Image> picture, final Consumer<Image> onArrival);

}
