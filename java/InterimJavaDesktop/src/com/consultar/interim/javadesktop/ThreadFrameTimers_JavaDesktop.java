package com.consultar.interim.javadesktop;

import com.consultar.interim.host.room.*;

public class ThreadFrameTimers_JavaDesktop implements FrameTimers_JavaDesktop {

   @Override
   public FrameTimer timerOf(final Runnable frame) {
      return new ThreadFrameTimer_JavaDesktop(frame);
   }

}
