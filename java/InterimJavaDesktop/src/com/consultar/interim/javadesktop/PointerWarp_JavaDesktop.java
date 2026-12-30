package com.consultar.interim.javadesktop;

import java.awt.*;

public interface PointerWarp_JavaDesktop {

   void capture();

   void centre();

   void release();

   void centringFailed();

   Point pointer();

   int centreX();

   int centreY();

}
